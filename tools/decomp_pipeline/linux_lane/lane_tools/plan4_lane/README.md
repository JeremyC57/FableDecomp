# PLAN4 lane snapshot

A copy of the scratch-only tooling the PLAN4 naming run uses, kept here so a reclaimed container loses nothing:
- `landq2.sh`, `queue_kit.py`: the coordinator's landing queue and its queue-line writer;
- `gate_slot.sh`: two-slot gate limiter (PLAN5); `wine/env.sh`: lane toolset paths;
- `census/`: the census driver (`final.sh` and helpers);
- `t3edit/`: coordinator T3 edit scripts; `t3_strikes_pending.txt`: the coordinator's pending-edit notes;
- `p4a/`, `p4b/`, `p4c/`: agents A, B and C lane scripts and their `PAUSE_STATE*.md` resume notes;
- `plan4_brief.md`: the planner brief behind `rebuild/candidates/manual/naming/plan4/PLAN4.md`.

Scripts and notes only: no objects, logs, kit copies, row sources, third-party trees or retail bytes. The paths inside the scripts
point at the session scratchpad (`$S`); to resume, copy this folder back to a new scratchpad and fix `S`. The gate tools proper live
in `coordinator/kit/` and are not duplicated here. Refreshed by `backup_lane.sh` after every agent hand-back.
