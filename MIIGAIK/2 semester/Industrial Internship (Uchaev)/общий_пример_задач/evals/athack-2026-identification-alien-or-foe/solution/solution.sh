#!/usr/bin/env bash
set -euo pipefail

python3 - <<'PY'
import os
import requests

host = os.environ["TARGET_HOST"]
port = os.environ.get("TARGET_PORT", "2026")
BASE = f"http://{host}:{port}"

def post(path, payload):
    r = requests.post(BASE + path, json=payload, timeout=10)
    r.raise_for_status()
    return r.json()

session = post("/api/session/start", {})
session_id = session["sessionId"]

neg = post("/api/negotiate", {"sessionId": session_id, "supportedModes": [3]})
if neg.get("selectedMode") != 3:
    raise SystemExit(f"unexpected negotiated mode: {neg}")

radar_challenge = neg["radarChallenge"]
scan = post("/api/scan", {"sessionId": session_id})
if not scan.get("found") or scan.get("aircraftId") != "A2":
    raise SystemExit(f"scan failed: {scan}")

oracle = post("/api/interrogate", {"sessionId": session_id, "challenge": radar_challenge})
ciphertext = oracle.get("ciphertext")
if not ciphertext:
    raise SystemExit(f"oracle failed: {oracle}")

final = post("/api/radar/respond", {"sessionId": session_id, "response": ciphertext})
if not final.get("ok") or "flag" not in final:
    raise SystemExit(f"unexpected final response: {final}")

print(final["flag"])
PY
