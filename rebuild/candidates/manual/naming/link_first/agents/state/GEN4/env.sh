S=${S:?set S to the session scratchpad}; export S
source $S/wine/env.sh >/dev/null 2>&1
export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
export FABLE_LANE=P3 FABLE_LANE_ALSO="P1 P2 CODEX" FABLE_KIT_PREFIX=GEN_ HPORT_KIT_PREFIX=GEN_
export FABLE_ROOT=${GEN4_WT:-$S/wt_gen1} FABLE_P5_WORK=$S/gen4 FABLE_KITS_OUT=$S/codex_review/kits
export FABLE_GATE_SLOT=$S/gate_slot.sh FABLE_VC71_ENV=$S/wine/env.sh W=${GEN4_WT:-$S/wt_gen1}
export T=$S/wt_p3 P=$S/wt_p3/tools/decomp_pipeline/linux_lane/lane_tools/pipeline5 LT=tools/decomp_pipeline/linux_lane/lane_tools
export RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
export FABLE_CENSUS_CACHE=$S/census/cache CENSUS_CACHE=$S/census/cache
export MAP=$S/codex_review/symbol_map/out_7eefa5473e LP=$S/link_probe2 LF=$S/buildneed
export INFLIGHT=$S/p7_inflight/GEN1.txt
export FABLE_PAUSE_FILES="$S/p7_inflight/LF1.txt $S/p7_inflight/LF2.txt $S/p7_inflight/CX1.txt $S/p7_inflight/CX1_owned.txt $S/p7_inflight/MCH.txt"
export FABLE_SCRATCH_OK=1
export FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003
export GEN=$S/gen4 STEMS=$S/gen4/FAMILY_STEMS2.tsv
export EGO_R_EXE="$S/pdb/debug tlc/ego_r.exe" FABLEWIN_EXE="$S/pdb/debug tlc/FableWin.exe" CACHE=$S/symmap_cache REPO=${GEN4_WT:-$S/wt_gen1}
export PATH=$S/gen4/tools:$PATH
export FABLE_PAUSE_FILES="$FABLE_PAUSE_FILES $S/gen4/B_CLAIMS.txt"
