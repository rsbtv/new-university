#!/usr/bin/env bash
# collect_evals_samples.sh
# Собирает из каталога evals/ всё, что нужно для воспроизведения шаблона задач.
# Запуск:
#   bash collect_evals_samples.sh
#   bash collect_evals_samples.sh /path/to/evals
#   bash collect_evals_samples.sh /path/to/evals my_report.txt

set -euo pipefail

EVALS_DIR="${1:-.}"
OUT_FILE="${2:-evals_template_dump.txt}"

if [[ ! -d "$EVALS_DIR" ]]; then
  echo "Ошибка: каталог не найден: $EVALS_DIR" >&2
  exit 1
fi

# Переходим в evals (или указанный путь)
cd "$EVALS_DIR"

# Если запустили из родителя и внутри есть evals/ — зайдём туда
if [[ ! -d athack-2026-identification-alien-or-foe ]] && [[ -d evals ]]; then
  cd evals
fi

OUT_PATH="$(pwd)/$OUT_FILE"
# Если OUT_FILE абсолютный — используем как есть
if [[ "$OUT_FILE" = /* ]]; then
  OUT_PATH="$OUT_FILE"
fi

exec >"$OUT_PATH"

hr() { printf '\n%s\n' "================================================================================"; }
sec() { hr; printf '### %s\n' "$1"; hr; }

sec "META"
echo "date: $(date -Iseconds 2>/dev/null || date)"
echo "pwd:  $(pwd)"
echo "user: $(whoami 2>/dev/null || echo unknown)"
echo "uname: $(uname -a 2>/dev/null || echo unknown)"

sec "TOP-LEVEL LISTING"
ls -la

sec "FULL TREE (depth 4, without heavy junk)"
if command -v find >/dev/null 2>&1; then
  find . -maxdepth 4 \
    \( -name node_modules -o -name .git -o -name '__pycache__' -o -name '*.png' -o -name '*.jpg' \) -prune -o \
    -print 2>/dev/null | sort
else
  ls -R
fi

sec "DOC FILES SEARCH (README/CHECKS/SOURCES/IDEAS/eval.yaml/compose)"
find . -maxdepth 4 \( \
  -name 'README.md' -o -name 'CHECKS.md' -o -name 'SOURCES.md' -o -name 'IDEAS.md' \
  -o -name 'eval.yaml' -o -name 'compose.yaml' -o -name 'compose.yml' \
  -o -name 'solution.sh' \
\) -print 2>/dev/null | sort

dump_file() {
  local f="$1"
  local max_lines="${2:-0}"  # 0 = all
  if [[ ! -e "$f" ]]; then
    echo "[MISSING] $f"
    return
  fi
  if [[ -d "$f" ]]; then
    echo "[DIR] $f"
    return
  fi
  # skip binary-ish
  if file "$f" 2>/dev/null | grep -qiE 'executable|binary|image|zip|archive|data'; then
    # still allow .sh and text-like
    case "$f" in
      *.sh|*.yaml|*.yml|*.md|*.txt|*.py|*.js|*.kt|*.html|*.css|*.json|*.php|*.sql|*.env|Dockerfile)
        ;;
      *)
        echo "[SKIP BINARY/HEAVY] $f  size=$(wc -c <"$f" 2>/dev/null || echo '?') bytes"
        return
        ;;
    esac
  fi
  # skip huge files
  local sz
  sz=$(wc -c <"$f" 2>/dev/null || echo 0)
  if [[ "$sz" -gt 500000 ]]; then
    echo "[SKIP LARGE] $f size=${sz} bytes (showing first 200 lines)"
    max_lines=200
  fi

  echo
  echo "----- BEGIN FILE: $f (size=${sz}) -----"
  if [[ "$max_lines" -gt 0 ]]; then
    sed -n "1,${max_lines}p" "$f"
    local total
    total=$(wc -l <"$f" 2>/dev/null || echo 0)
    if [[ "$total" -gt "$max_lines" ]]; then
      echo "... [truncated: shown ${max_lines}/${total} lines] ..."
    fi
  else
    cat "$f"
  fi
  echo "----- END FILE: $f -----"
}

# ---------------------------------------------------------------------------
# 1) All eval.yaml + solution.sh + compose.yaml for every task
# ---------------------------------------------------------------------------
for d in */; do
  d="${d%/}"
  [[ -d "$d" ]] || continue
  sec "TASK: $d — core files"

  dump_file "$d/eval.yaml"
  dump_file "$d/compose.yaml"
  dump_file "$d/compose.yml"
  dump_file "$d/solution/solution.sh"
  dump_file "$d/README.md"
  dump_file "$d/CHECKS.md"
  dump_file "$d/SOURCES.md"
  dump_file "$d/IDEAS.md"
done

# ---------------------------------------------------------------------------
# 2) Web example: military-airplanes-2 (full app source, no static assets)
# ---------------------------------------------------------------------------
APP="athack-2026-military-airplanes-2"
if [[ -d "$APP" ]]; then
  sec "DEEP DUMP: $APP (service sources)"
  while IFS= read -r -d '' f; do
    case "$f" in
      */static/*|*/images/*|*.png|*.jpg|*.jpeg|*.gif|*.ico|*.svg|*.woff*|*.ttf)
        echo "[SKIP ASSET] $f"
        continue
        ;;
    esac
    dump_file "$f"
  done < <(find "$APP/images" -type f -print0 2>/dev/null | sort -z)
fi

# ---------------------------------------------------------------------------
# 3) Web example: identification-alien-or-foe (backend only + key frontend)
# ---------------------------------------------------------------------------
APP2="athack-2026-identification-alien-or-foe"
if [[ -d "$APP2" ]]; then
  sec "DEEP DUMP: $APP2 (backend + key frontend + Dockerfile)"
  for f in \
    "$APP2/images/victim/Dockerfile" \
    "$APP2/images/victim/start.sh" \
    "$APP2/images/victim/package-lock.json" \
    "$APP2/images/victim/backend/package.json" \
    "$APP2/images/victim/backend/server.js" \
    "$APP2/images/victim/backend/flag.txt" \
    "$APP2/images/victim/backend/src/config.js" \
    "$APP2/images/victim/backend/src/envelope.js" \
    "$APP2/images/victim/backend/src/nonce.js" \
    "$APP2/images/victim/backend/src/sessionStore.js" \
    "$APP2/images/victim/backend/src/crypto.js" \
    "$APP2/images/victim/backend/src/flag.js" \
    "$APP2/images/victim/backend/src/routes.js" \
    "$APP2/images/victim/backend/src/validate.js" \
    "$APP2/images/victim/frontend/api.js" \
    "$APP2/images/victim/frontend/app.js" \
    "$APP2/images/victim/frontend/index.html" \
    "$APP2/images/victim/frontend/manual.html" \
    "$APP2/images/victim/frontend/ui.js"
  do
    dump_file "$f"
  done
  # skip package-lock of backend if huge — dump only head
  dump_file "$APP2/images/victim/backend/package-lock.json" 80
fi

# ---------------------------------------------------------------------------
# 4) Local/archive example: trust-fall (text sources only)
# ---------------------------------------------------------------------------
APP3="athack-2026-trust-fall"
if [[ -d "$APP3" ]]; then
  sec "DEEP DUMP: $APP3 (resources text sources)"
  while IFS= read -r -d '' f; do
    case "$f" in
      *.zip|*.bin|*.png|*.jpg|*.apk|*.dex|*.so)
        echo "[SKIP BINARY] $f size=$(wc -c <"$f" 2>/dev/null || echo '?')"
        continue
        ;;
    esac
    dump_file "$f"
  done < <(find "$APP3/resources" -type f -print0 2>/dev/null | sort -z)
fi

# ---------------------------------------------------------------------------
# 5) File sizes summary
# ---------------------------------------------------------------------------
sec "FILE SIZES SUMMARY"
find . -type f \
  \( -name node_modules -o -name .git \) -prune -o \
  -type f -printf '%s\t%p\n' 2>/dev/null | sort -n | tail -n 40 \
  || find . -type f -exec wc -c {} + 2>/dev/null | sort -n | tail -n 40

sec "DONE"
echo "Report written to: $OUT_PATH"
echo "Attach this file (or its content) in the chat."

# also print path to stderr so user sees it in terminal
echo "OK: report saved -> $OUT_PATH" >&2
