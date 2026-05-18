#!/usr/bin/env python3
"""
Generate license keys for Local Mesh Composer.
Called by Stripe webhook after successful payment.
"""

import hashlib
import secrets
import sys

def generate_key() -> str:
    """Generate a LMCP-XXXX-XXXX-XXXX-XXXX format key with checksum."""
    segments = [secrets.token_hex(2).upper() for _ in range(3)]
    
    # Generate checksum from first 3 segments
    to_hash = "LMCP" + "".join(segments)
    checksum = hashlib.sha256(to_hash.encode()).hexdigest()[:4].upper()
    
    segments.append(checksum)
    return f"LMCP-{'-'.join(segments)}"

def validate_key(key: str) -> bool:
    """Validate key checksum."""
    if not key.startswith("LMCP-"):
        return False
    
    parts = key.split("-")
    if len(parts) != 5:
        return False
    
    to_hash = "".join(parts[:4])
    expected_checksum = hashlib.sha256(to_hash.encode()).hexdigest()[:4].upper()
    
    return parts[4] == expected_checksum

if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] == "validate":
        # Validate mode
        key = sys.argv[2] if len(sys.argv) > 2 else ""
        print("valid" if validate_key(key) else "invalid")
    else:
        # Generate mode
        print(generate_key())
