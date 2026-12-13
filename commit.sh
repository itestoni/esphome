#!/usr/bin/env bash
set -euo pipefail

REPO_DIR="${1:-$HOME/src/esphome-fork}"
COMMIT_MSG="${2:-debug(daikin_madoka): log raw fan speed TLV values}"
DO_PUSH="${PUSH:-1}"

if [[ ! -d "$REPO_DIR/.git" ]]; then
  echo "Errore: '$REPO_DIR' non è un repository Git valido." >&2
  exit 1
fi

cd "$REPO_DIR"

BRANCH="$(git rev-parse --abbrev-ref HEAD)"
echo "Repository: $REPO_DIR"
echo "Branch:     $BRANCH"

git status -s

if git diff --quiet && git diff --cached --quiet && [[ -z "$(git ls-files --others --exclude-standard)" ]]; then
  echo "Nessuna modifica da committare."
  exit 0
fi

echo ""
echo "Riepilogo modifiche:"
git diff --stat || true

echo ""
read -r -p "Procedere con git add -A e commit ('$COMMIT_MSG')? [s/N] " ans
if [[ ! "$ans" =~ ^[sS]$ ]]; then
  echo "Operazione annullata."
  exit 0
fi

git add -A
git commit -m "$COMMIT_MSG"

if [[ "$DO_PUSH" == "1" ]]; then
  echo "Push su origin/$BRANCH..."
  git push -u origin "$BRANCH"
fi

git log -n 1 --stat