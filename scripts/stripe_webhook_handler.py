#!/usr/bin/env python3
"""
Stripe webhook handler for Local Mesh Composer.
Listens for checkout.session.completed events and generates license keys.
"""

import os
import sqlite3
import stripe
from flask import Flask, request, jsonify
from generate_license_key import generate_key

app = Flask(__name__)

stripe.api_key = os.environ.get("STRIPE_SECRET_KEY")

def license_db_path() -> str:
    return os.environ.get("LICENSE_DB_PATH", "licenses.sqlite3")

def webhook_secret() -> str | None:
    return os.environ.get("STRIPE_WEBHOOK_SECRET")

def init_db() -> None:
    with sqlite3.connect(license_db_path()) as conn:
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS licenses (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                checkout_session_id TEXT NOT NULL UNIQUE,
                customer_email TEXT,
                license_key TEXT NOT NULL,
                created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
            )
            """
        )

def customer_email_from_session(session: dict) -> str | None:
    customer_details = session.get("customer_details") or {}
    return customer_details.get("email") or session.get("customer_email")

def license_for_checkout(session: dict) -> dict:
    session_id = session["id"]
    customer_email = customer_email_from_session(session)

    init_db()
    with sqlite3.connect(license_db_path()) as conn:
        conn.row_factory = sqlite3.Row
        existing = conn.execute(
            "SELECT id, checkout_session_id, customer_email, license_key FROM licenses WHERE checkout_session_id = ?",
            (session_id,),
        ).fetchone()
        if existing:
            return dict(existing)

        license_key = generate_key()
        cursor = conn.execute(
            """
            INSERT INTO licenses (checkout_session_id, customer_email, license_key)
            VALUES (?, ?, ?)
            """,
            (session_id, customer_email, license_key),
        )
        return {
            "id": cursor.lastrowid,
            "checkout_session_id": session_id,
            "customer_email": customer_email,
            "license_key": license_key,
        }

def redacted_email(email: str | None) -> str:
    if not email or "@" not in email:
        return "unknown"
    name, domain = email.split("@", 1)
    return f"{name[:2]}***@{domain}"

@app.route("/webhook", methods=["POST"])
def stripe_webhook():
    payload = request.data
    sig_header = request.headers.get("Stripe-Signature")

    secret = webhook_secret()
    if not secret:
        return jsonify({"error": "Webhook secret is not configured"}), 500
    
    try:
        event = stripe.Webhook.construct_event(
            payload, sig_header, secret
        )
    except ValueError:
        return jsonify({"error": "Invalid payload"}), 400
    except stripe.error.SignatureVerificationError:
        return jsonify({"error": "Invalid signature"}), 400
    
    if event["type"] == "checkout.session.completed":
        session = event["data"]["object"]
        license_record = license_for_checkout(session)
        customer_email = license_record.get("customer_email")

        # Do not print or return the license key from the webhook response.
        # Email delivery can read the key from the local license store.
        app.logger.info(
            "license ready for checkout %s (%s)",
            license_record["checkout_session_id"],
            redacted_email(customer_email),
        )

        return jsonify({
            "status": "success",
            "license_id": license_record["id"],
            "delivery": "pending_email",
        })
    
    return jsonify({"status": "ignored"}), 200

if __name__ == "__main__":
    init_db()
    app.run(port=4242)
