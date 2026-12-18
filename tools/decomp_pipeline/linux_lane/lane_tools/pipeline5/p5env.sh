# p5env.sh: sourced by the pipeline5 shell tools. Loads the settings (p5cfg.py), offers p5_compiler (source FABLE_VC71_ENV, then the
# settings again: a compiler setup script may set FABLE_ROOT itself) and p5_reset (the reset guard, then the worktree at the fetched tip).
P5DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
P5_EXPORTS=$(python3 "$P5DIR/p5cfg.py" sh) || { echo "p5cfg.py failed"; exit 1; }
eval "$P5_EXPORTS"
p5_compiler() {
  if [ -n "$FABLE_VC71_ENV" ]; then source "$FABLE_VC71_ENV" >/dev/null 2>&1 || { echo "FABLE_VC71_ENV $FABLE_VC71_ENV failed"; exit 1; }; fi
  eval "$P5_EXPORTS"; export W=$FABLE_ROOT
}
p5_reset() {
  python3 "$P5DIR/p5cfg.py" guard >/dev/null || { python3 "$P5DIR/p5cfg.py" guard; exit 4; }
  cd "$FABLE_ROOT" || exit 1
  git checkout -q -- . ; git clean -fdq -- "$FABLE_PENDING"; git fetch -q "$FABLE_REMOTE" "$FABLE_BRANCH"; git checkout -q --detach FETCH_HEAD || exit 1
}
