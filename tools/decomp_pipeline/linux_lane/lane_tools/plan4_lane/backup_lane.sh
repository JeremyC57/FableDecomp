#!/bin/bash
# backup_lane.sh "reason": snapshot the scratch-only lane tooling (queue, census driver, coordinator edit scripts, both agents'
# lane scripts, pause notes, briefs) into tools/.../plan4_lane/ through wt_coord, commit and push. Scripts and notes only:
# no objects, logs, kit copies, row sources, third-party trees or retail bytes.
set -u
S=/tmp/claude-0/s/998039617953/scratchpad; W=$S/wt_coord
D=tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane
git -C $W fetch -q origin FullDecomp && git -C $W checkout -q --detach FETCH_HEAD || exit 1
cd $S
pick() { find "$@" -type f \( -name '*.py' -o -name '*.sh' -o -name 'PAUSE_STATE*.md' -o -name 'README*.md' \) -size -200k 2>/dev/null \
  | grep -v -E '/(kits|runs|stage|logs|out|cache|shards|work|real46|vl|new|stlsrc_dl|a|b|wd|kt|replay|test)/|/troot|/P4[AB]_[A-Z0-9_]+/|land_check\.sh$'; }
{ ls landq2.sh queue_kit.py backup_lane.sh gate_slot.sh wine/env.sh t3_strikes_pending.txt plan4_brief.md n1_next_handoffs.tsv 2>/dev/null; pick t3edit census p4a p4b p4c; find p4a p4b -path '*/port/*.cpp' -size -200k 2>/dev/null; ls p4a/c7/*_proof_r11.tsv p4a/r12/*.tsv p4b/r8_pairs_class.tsv p4b/r7fix/*.txt p4b/r7fix/*.tsv p4b/r7fix11/*.txt p4b/r7fix11/*.tsv p4b/r7fix11/*.patch p4b/r7fix12/*.txt p4b/r7fix12/*.tsv p4b/r7fix12/*.patch 2>/dev/null | while read f; do [ $(stat -c %s "$f") -lt 204800 ] && echo "$f"; done; } | sort -u > $S/.backup_list
rm -rf $W/$D; while read -r f; do mkdir -p "$W/$D/$(dirname "$f")"; cp "$f" "$W/$D/$f"; done < $S/.backup_list
cat > $W/$D/README.md <<'RD'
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
RD
cd $W && git add -A $D && { git diff --cached --quiet && echo "backup: no change"; } || { git commit -q -m "tools: PLAN4 lane snapshot (${1:-refresh}): queue, census driver, coordinator scripts, agent lane scripts and pause notes

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01BuaLu9xVTMM9F5GsEcYsw2" && for i in 1 2 3 4; do git push -q origin HEAD:FullDecomp && break; git fetch -q origin FullDecomp && git merge -q --no-edit FETCH_HEAD; sleep $((i*2)); done; git log --oneline -1; }
echo "files: $(wc -l < $S/.backup_list)  size: $(du -sh $W/$D | cut -f1)"
