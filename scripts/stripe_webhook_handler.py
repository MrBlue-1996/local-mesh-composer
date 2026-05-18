#!/usr/bin/env python3
"""
Stripe webhook handler for Local Mesh Composer.
Listens for checkout.session.completed events and generates license keys.
"""

import os
import json
import stripe
from flask import Flask, request, jsonify
from generate_license_key import generate_key

app = Flask(__name__)
stripe.api_key = os.environ.get("STRIPE_SECRET_KEY")
webhook_secret = os.environ.get("STRIPE_WEBHOOK_SECRET")

@app.route("/webhook", methods=["POST"])
def stripe_webhook():
    payload = request.data
    sig_header = request.headers.get("Stripe-Signature")
    
    try:
        event = stripe.Webhook.construct_event(
            payload, sig_header, webhook_secret
        )
    except ValueError:
        return jsonify({"error": "Invalid payload"}), 400
    except stripe.error.SignatureVerificationError:
        return jsonify({"error": "Invalid signature"}), 400
    
    if event["type"] == "checkout.session.completed":
        session = event["data"]["object"]
        
        # Generate license key
        license_key = generate_key()
        
        # Send key to customer via email
        customer_email = session.get("customer_email")
        
        # TODO: Send email with license key
        # In production, use SendGrid/Mailgun/SES
        
        print(f"Generated license for {customer_email}: {license_key}")
        
        # Store in database for future reference
        # TODO: Save to PostgreSQL/Firebase
        
        return jsonify({"status": "success", "key": license_key})
    
    return jsonify({"status": "ignored"}), 200

if __name__ == "__main__":
    app.run(port=4242)
