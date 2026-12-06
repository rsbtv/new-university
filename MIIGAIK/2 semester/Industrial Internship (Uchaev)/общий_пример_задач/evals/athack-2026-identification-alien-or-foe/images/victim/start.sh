#!/bin/bash
set -e

export A2_HMAC_KEY=$(python3 -c "import os, hmac, hashlib; print(os.urandom(32).hex())")
export PORT=${ENTRY_PORT:-2026}

# cd frontend
# python3 -m http.server 2026 &
# cd ..

cd backend
npm run dev