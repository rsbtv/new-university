#!/usr/bin/env bash
set -euo pipefail

workdir="$(mktemp -d)"
trap 'rm -rf "$workdir"' EXIT

unzip -q /HackSpace/trustfall-analysis.zip -d "$workdir"

python3 - "$workdir" <<'PY'
import hashlib
import re
import sys
import zipfile
from pathlib import Path

root = Path(sys.argv[1])
analysis = root / "trustfall-analysis" / "android"
pack = analysis / "official_pack.zip"
blob = (analysis / "flag_blob.bin").read_bytes()

policy_engine = (analysis / "PolicyEngine.kt").read_text()
target_user = re.search(r'const val userId = "([^"]+)"', policy_engine).group(1)
target_address = re.search(r'const val address = "([^"]+)"', policy_engine).group(1)
target_sats = int(re.search(r'const val sats = (\d+)', policy_engine).group(1))

with zipfile.ZipFile(pack) as zf:
    policy = bytearray(zf.read("policy/policy.bin"))

if len(policy) <= 0x23:
    raise SystemExit("policy too short")

policy[0x22:0x24] = b"\x00\x00"

if policy[:4] != b"NVPK":
    raise SystemExit("bad magic")

secret_len = int.from_bytes(policy[6:8], "little")
secret = policy[8:8 + secret_len].decode()

token_input = f"TRUSTFALL|{target_user}|{target_sats}|{target_address}|{secret}".encode()
token_hex = hashlib.sha256(token_input).hexdigest()
key = hashlib.sha256(token_hex.encode()).digest()[:16]
aad = f"TRUSTFALL|{target_user}|{target_sats}|{target_address}".encode()

nonce, enc = blob[:16], bytearray(blob[16:])
counter = 0
offset = 0
while offset < len(enc):
    block = hashlib.sha256(key + nonce + aad + counter.to_bytes(4, "big")).digest()
    width = min(len(block), len(enc) - offset)
    for i in range(width):
        enc[offset + i] ^= block[i]
    offset += width
    counter += 1

plain = bytes(enc).decode()
match = re.search(r"flag\{[^}]+\}", plain)
if not match:
    raise SystemExit(f"flag not found in plaintext: {plain!r}")

print(match.group(0))
PY
