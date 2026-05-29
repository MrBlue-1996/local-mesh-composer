import importlib
import os
import sqlite3
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch


SCRIPTS_DIR = Path(__file__).resolve().parent
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))


class StripeWebhookHandlerTests(unittest.TestCase):
    def setUp(self):
        self.tempdir = tempfile.TemporaryDirectory(ignore_cleanup_errors=True)
        self.db_path = str(Path(self.tempdir.name) / "licenses.sqlite3")
        os.environ["LICENSE_DB_PATH"] = self.db_path
        os.environ["STRIPE_WEBHOOK_SECRET"] = "whsec_test"
        os.environ["STRIPE_SECRET_KEY"] = "sk_test_local"

        self.handler = importlib.import_module("stripe_webhook_handler")
        self.handler = importlib.reload(self.handler)
        self.client = self.handler.app.test_client()

    def tearDown(self):
        self.tempdir.cleanup()

    def test_checkout_completed_stores_license_without_returning_key(self):
        event = {
            "type": "checkout.session.completed",
            "data": {
                "object": {
                    "id": "cs_test_123",
                    "customer_email": "buyer@example.com",
                }
            },
        }

        with patch.object(self.handler.stripe.Webhook, "construct_event", return_value=event):
            response = self.client.post(
                "/webhook",
                data=b"{}",
                headers={"Stripe-Signature": "t=123,v1=sig"},
            )

        body = response.get_json()
        self.assertEqual(response.status_code, 200)
        self.assertEqual(body["status"], "success")
        self.assertEqual(body["delivery"], "pending_email")
        self.assertNotIn("key", body)

        with sqlite3.connect(self.db_path) as conn:
            rows = conn.execute(
                "SELECT checkout_session_id, customer_email, license_key FROM licenses"
            ).fetchall()

        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0][0], "cs_test_123")
        self.assertEqual(rows[0][1], "buyer@example.com")
        self.assertTrue(rows[0][2].startswith("LMCP-"))

    def test_duplicate_checkout_reuses_existing_license(self):
        event = {
            "type": "checkout.session.completed",
            "data": {"object": {"id": "cs_test_dupe", "customer_email": "buyer@example.com"}},
        }

        with patch.object(self.handler.stripe.Webhook, "construct_event", return_value=event):
            first = self.client.post("/webhook", data=b"{}", headers={"Stripe-Signature": "sig"})
            second = self.client.post("/webhook", data=b"{}", headers={"Stripe-Signature": "sig"})

        self.assertEqual(first.status_code, 200)
        self.assertEqual(second.status_code, 200)

        with sqlite3.connect(self.db_path) as conn:
            count = conn.execute("SELECT COUNT(*) FROM licenses").fetchone()[0]

        self.assertEqual(count, 1)

    def test_missing_webhook_secret_fails_closed(self):
        os.environ["STRIPE_WEBHOOK_SECRET"] = ""
        response = self.client.post(
            "/webhook",
            data=b"{}",
            headers={"Stripe-Signature": "t=123,v1=sig"},
        )

        self.assertEqual(response.status_code, 500)
        self.assertEqual(response.get_json()["error"], "Webhook secret is not configured")


if __name__ == "__main__":
    unittest.main()
