# env.sh: sourced by every C32X tool. Every path comes from $S (the scratchpad root) or an override variable, never a fixed path.
#   S   scratchpad root (required)          A   agent folder        (default $S/w23/agentC32X)
#   W   worktree / repo root (FABLE_ROOT)   (default $S/w23/wt_BEH69)
#   X   Codex pass 32 return                (default $W/rebuild/candidates/manual/pending/2026-12-11_codex_pass32_return)
#   C   this tool tree (set from the tool's own location)    LT  the repo's lane_tools
#   C32X_VC71  compiler root for fx/cc.sh and the graders (default: FABLE_VC71 from $S/wine/env.sh)
#   FABLE_EXE  the retail Fable.exe (oracles for new rows, literal checks); required by tools/gp.py only
: "${S:?set S to the scratchpad root, e.g. export S=/tmp/claude-0/s/<id>/scratchpad}"
export S
export A=${A:-$S/w23/agentC32X}
export W=${W:-$S/w23/wt_BEH69}
export X=${X:-$W/rebuild/candidates/manual/pending/2026-12-11_codex_pass32_return}
export LT=$W/tools/decomp_pipeline/linux_lane/lane_tools
export FABLE_EXE="${FABLE_EXE:-$S/dl/game/Fable The Lost Chapters/Fable.exe}"   # pk_all / gates read it; set in every shell (coordinator note 2026-12-12)
export PYTHONDONTWRITEBYTECODE=1
# c32_lane: the Wine lane (wine prefix, compiler, objdump) with the worktree as FABLE_ROOT
c32_lane() {
  [ -f "$S/wine/env.sh" ] && source "$S/wine/env.sh" >/dev/null 2>&1
  export FABLE_ROOT=$W FABLE_REPO=$W
  [ -n "${C32X_VC71:-}" ] && export FABLE_VC71=$C32X_VC71
  pgrep -x wineserver >/dev/null 2>&1 || pgrep -x wineserver32 >/dev/null 2>&1 || wine cmd /c exit </dev/null >/dev/null 2>&1
  return 0
}
# c32_obj <dir> <addr>: the first <addr>.obj under <dir> (verify_and_land's sharded work layout)
c32_obj() { find "$1" -name "$2.obj" 2>/dev/null | head -1; }
