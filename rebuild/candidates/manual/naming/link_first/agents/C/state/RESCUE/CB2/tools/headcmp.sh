# headcmp.sh KIT : FILES.tsv's head_sha1 of each replaced file against the present origin/FullDecomp-C
S=/tmp/claude-0/s/912842151751/scratchpad; X=$S/codex_review/kits/$1; cd $S/wt_cb2_g; n=0; b=0
while IFS=$'\t' read -r p s l q k h; do [ "$k" = replace ] || { [ "$k" = add ] && git cat-file -e origin/FullDecomp-C:$p 2>/dev/null && { echo "ADDED ALREADY $p"; b=1; }; continue; }; n=$((n+1)); [ "$(git show origin/FullDecomp-C:$p | sha1sum | cut -c1-40)" = "$h" ] || { echo "CHANGED $p"; b=1; }; done < <(tail -n +2 $X/FILES.tsv | tr -d '\r')
echo "headcmp $1 at $(git log -1 --format=%h origin/FullDecomp-C): $n replaced files read, $([ $b = 0 ] && echo all as at the build || echo CHANGED)"
