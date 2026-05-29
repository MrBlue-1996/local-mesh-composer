# Monetization
Model: one_time
Price: 3900
Currency: usd
Interval: none
Value Proposition: Unlock unlimited MIDI generation length, MIDI file export, and all future algorithm updates for music producers who need complementary parts beyond 4-bar loops.

Webhook delivery note:
- `scripts/stripe_webhook_handler.py` stores generated license keys in `LICENSE_DB_PATH`.
- The webhook response never returns the license key.
- Duplicate `checkout.session.completed` events reuse the existing license for the Stripe Checkout session.
- Email delivery can read the saved key from the license store after the webhook has verified the Stripe signature.
