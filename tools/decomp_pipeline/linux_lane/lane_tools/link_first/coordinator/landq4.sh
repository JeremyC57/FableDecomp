#!/bin/bash
# landq4.sh (landq3 + failed kits set aside: a kit whose gate refuses it goes to $S/landq.aside and the queue goes on; two in a row, a failed commit or an
# incomplete restore still stop it) : landq.sh with per-line kit roots. Queue line: kit<TAB>subject<TAB>body[<TAB>kit_dir[<TAB>tag[<TAB>title]]]; missing
# fields default to KIT_DIR / TAG / TITLE from the environment. Done kits go to $S/landq.done keyed by kit; stops at the first failure.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd /home/user/FableDecomp
export S CLAUDE_SESSION_URL=https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu
DKD=${KIT_DIR:-rebuild/candidates/manual/pending/2026-12-15_advisor_work}; DTAG=${TAG:-adv}; DTITLE="${TITLE:-advisor work, kit}"
source $S/wine/env.sh >/dev/null 2>&1; touch $S/landq.txt $S/landq.done $S/landq.aside; rm -f $S/landq.stop; nfail=0
F=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh
while true; do
  line=$(awk -F'\t' 'FILENAME!=ARGV[ARGC-1]{d[$1]=1; next} !($1 in d){print; exit}' $S/landq.done $S/landq.aside $S/landq.txt)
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
    nfail=0; echo "$k	$h" >> $S/landq.done; echo "$(date +%T) $k landed $h"
    [ -n "$TAG" ] && [ -n "$k" ] && [ -d "$S/land_${TAG}_$k" ] && rm -rf "$S/land_${TAG}_$k"   # landing work dir: logs are already copied into the committed kit folder
  else why=$(grep -E 'CHAIN_STOP|RESTORE' $S/land_${TAG}_$k.out | head -2 | tr '\n' ' '); nfail=$((nfail + 1))
    # 2026-12-22 (GEN_HAND_2): a refused kit's own new files stay untracked after the restore; remove those that equal the kit's stage copy, nothing else
    kp=$(ls -d rebuild/candidates/manual/pending/*/$k 2>/dev/null | tail -1); [ -n "$kp" ] && git status --porcelain --untracked-files=all | sed -n 's/^?? //p' | while read -r u; do [ -f "$kp/stage/$u" ] && cmp -s "$u" "$kp/stage/$u" && rm -- "$u" && echo "$(date +%T) $k: removed its own leftover $u"; done
    if [ $nfail -lt 2 ] && [[ "$why" == *"CHAIN_STOP land_check"* ]] && [[ "$why" != *RESTORE* ]] && [ -z "$(git status --porcelain)" ]; then
      printf '%s\t%s\t%s\n' "$k" "$(date +%T)" "$why" >> $S/landq.aside; echo "$(date +%T) $k SET ASIDE: $why"; continue; fi
    echo "$(date +%T) $k FAILED: $why" | tee $S/landq.stop; exit 1; fi
done
