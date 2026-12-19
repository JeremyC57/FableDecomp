# inputs of the symbol-map generator (source this, then run gen_map.sh)
S=$S
export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
export EGO_R_EXE=$S/dl/debug_owner/ego_r.exe EGO_R_PDB=$S/dl/debug_owner/Ego_r.pdb
export FABLEWIN_EXE=$S/dl/debug_owner/FableWin.exe FABLEWIN_PDB=$S/dl/debug_owner/FableWin.pdb
export REPO=${REPO:-$S/wt_fable_ap}                      # a clean FullDecomp worktree (tracker NAMES.tsv, ghidra_out, oracles)
CX=$S/codex_in/review18/FableDecomp-CODEX-PLAN5-Review-18-adce34c586
export STARTS_GZ=$CX/retail_map/starts.tsv.gz             # retail function starts: address size kind
export CODEX_MAP=$CX/retail_map CODEX_PROBE=$CX/plan5/round18/checked/probe.tsv   # optional sources
export CACHE=$S/symmap_cache                              # pickles (features, PDB publics); delete to force a rebuild
