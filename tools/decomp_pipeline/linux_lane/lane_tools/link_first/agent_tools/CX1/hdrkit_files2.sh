#!/bin/bash
# hdrkit_files.sh KIT REV : rewrite FILES.tsv and logs/edits.patch of a header-only kit from its stage/ against REV
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; N=$S/codex_review/kits/$1; REV=${2:-origin/FullDecomp}; cd ${W:-$S/wt_cx1}
printf 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n' > $N/FILES.tsv; : > $N/logs/edits.patch; T=$S/p9_cx1/w/hk; mkdir -p $T
for s in $(cd $N/stage && find . -type f | sed 's|^\./||' | sort); do
  printf '%s\t%s\t%s\t%s\t%s\t%s\n' $s $(sha1sum $N/stage/$s|cut -c1-40) $(wc -l < $N/stage/$s) stage/$s replace $(git show $REV:$s | sha1sum | cut -c1-40) >> $N/FILES.tsv
  git show $REV:$s > $T/h; diff -u --label a/$s --label b/$s $T/h $N/stage/$s >> $N/logs/edits.patch; done; cat $N/FILES.tsv
