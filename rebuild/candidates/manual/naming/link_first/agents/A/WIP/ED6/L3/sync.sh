# sync.sh OLD NEW : bring lanes/ED2/snap/rebuild from commit OLD to NEW (worktree already on NEW)
cd $S/wt_ed2; git diff --no-renames --name-status $1 $2 -- rebuild | while IFS=$'\t' read -r s f; do d="$S/lanes/ED2/snap/$f"; if [ "$s" = D ]; then rm -f -- "$d"; else mkdir -p "$(dirname "$d")"; cp -p -- "$f" "$d"; fi; done
