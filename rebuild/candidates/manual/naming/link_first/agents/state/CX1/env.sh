# CX1 working env: main's p9_cx1.env plus the lane override that lets reserved.py pass binder rows of the Claude lanes
# (link_first ownership overrides plan5 assign; same form as p9_lf3.env / p9_lf4.env). Codex records count as own.
source /tmp/claude-0/s/998039617953/scratchpad/p9_cx1.env
export FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX"
export FABLE_PENDING=rebuild/candidates/manual/pending/2026-12-19_cx1
export PROOT=$S/p9_cx1/proot
export FABLE_PAUSE_FILES="$FABLE_PAUSE_FILES $S/p7_inflight/MCH.txt"
