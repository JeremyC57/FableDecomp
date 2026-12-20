#!/bin/bash
# landq3.sh (landq2 + work-dir cleanup) : landq.sh with per-line kit roots. Queue line: kit<TAB>subject<TAB>body[<TAB>kit_dir[<TAB>tag[<TAB>title]]]; missing
# fields default to KIT_DIR / TAG / TITLE from the environment. Done kits go to $S/landq.done keyed by kit; stops at the first failure.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd /home/user/FableDecomp
export S CLAUDE_SESSION_URL=https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu
DKD=${KIT_DIR:-rebuild/candidates/manual/pending/2026-12-15_advisor_work}; DTAG=${TAG:-adv}; DTITLE="${TITLE:-advisor work, kit}"
source $S/wine/env.sh >/dev/null 2>&1; touch $S/landq.txt $S/landq.done; rm -f $S/landq.stop
F=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh
while true; do
  line=$(awk -F'\t' 'FILENAME==ARGV[1]{d[$1]=1; next} !($1 in d){print; exit}' $S/landq.done $S/landq.txt)
  if [ -z "$line" ]; then [ -e $S/landq.end ] && { echo "$(date +%T) queue drained, end"; exit 0; }; sleep 30; continue; fi
  k=$(echo "$line" | cut -f1); subj=$(echo "$line" | cut -f2); body=$(echo "$line" | cut -f3)
  kd=$(echo "$line" | cut -sf4); tg=$(echo "$line" | cut -sf5); tt=$(echo "$line" | cut -sf6)
  export KIT_DIR=${kd:-$DKD} TAG=${tg:-$DTAG} TITLE="${tt:-$DTITLE}"
  [ -d "$KIT_DIR/$k" ] || { [ -z "$(git status --porcelain)" ] && git fetch -q origin FullDecomp && git merge -q --no-edit refs/remotes/origin/FullDecomp; }   # kits committed from an agent worktree reach the shared checkout only by this fetch
  [ -d "$KIT_DIR/$k" ] || { echo "$(date +%T) $k: no kit folder $KIT_DIR/$k" | tee $S/landq.stop; exit 1; }
  for i in $(seq 1 90); do [ -z "$(git status --porcelain)" ] && break; sleep 20; done
  [ -z "$(git status --porcelain)" ] || { echo "$(date +%T) $k: tree dirty for 30 min" | tee $S/landq.stop; exit 1; }
  git fetch -q origin FullDecomp && git merge -q --no-edit refs/remotes/origin/FullDecomp || { echo "$(date +%T) $k: sync with origin failed" | tee $S/landq.stop; exit 1; }   # merge, not ff-only: a local landing commit may be unpushed
  echo "$(date +%T) $k start ($TAG)"; bash $F $k "$subj" "$body" > $S/land_${TAG}_$k.out 2>&1
  if grep -q "LANDED_${TAG}_$k" $S/land_${TAG}_$k.out; then h=$(git log -40 --format='%h%x09%s' | awk -F'\t' -v s="$subj" '$2==s{print $1; exit}'); h=${h:-$(git log -1 --format=%h)}   # by subject: an agent push can land just before this read
    echo "$k	$h" >> $S/landq.done; echo "$(date +%T) $k landed $h"
    [ -n "$TAG" ] && [ -n "$k" ] && [ -d "$S/land_${TAG}_$k" ] && rm -rf "$S/land_${TAG}_$k"   # landing work dir: logs are already copied into the committed kit folder
  else echo "$(date +%T) $k FAILED: $(grep -E 'CHAIN_STOP|RESTORE' $S/land_${TAG}_$k.out | head -2 | tr '\n' ' ')" | tee $S/landq.stop; exit 1; fi
done
