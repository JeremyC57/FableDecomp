# rebase_in.sh KIT OLDSHA NEWSHA: brings in/KIT/hdr and in/KIT/src from the head they were made on to a newer head (git merge-file: ours = the kit, base = OLDSHA, theirs = NEWSHA);
# a header or source equal to the new head's leaves the kit (header) / is reported (source); conflicts are printed and the file is left as it was
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3; I=$L/in/$1; G="git -C /tmp/claude-0/s/912842151751/scratchpad/wt_cb3"; T=$(mktemp -d); n=0
$G ls-tree -r --name-only $3 rebuild/src/compiled > $T/ls
for f in $I/hdr/*.h $I/src/*.cpp; do b=$(basename $f); case $f in *.h) p=$(ls $I/hdr >/dev/null; echo rebuild/include/engine/$b); $G cat-file -e $3:$p 2>/dev/null || p=rebuild/include/stlport/$b;; *) p=$(grep "_$b$" $T/ls);; esac
  $G show $2:$p > $T/o 2>/dev/null || : > $T/o; $G show $3:$p > $T/n 2>/dev/null || { : > $T/n; }
  sed -i 's/\r$//' $T/o $T/n; cp $f $T/k; sed -i 's/\r$//' $T/k
  cmp -s $T/k $T/n && { case $f in *.h) echo "OUT $b (equal at the new head)"; rm $f; [ -f $I/NEW ] && { grep -v "/$b\$" $I/NEW > $T/new; cp $T/new $I/NEW; } 2>/dev/null;; *) echo "SAME $b";; esac; continue; }
  cmp -s $T/o $T/n && continue
  if [ -s $T/o ]; then if git merge-file -p $T/k $T/o $T/n > $T/m; then cp $T/m $f; n=$((n+1)); echo "MERGED $b"; else echo "CONFLICT $b"; fi; else echo "NEW AT HEAD, NOT OLD $b"; fi
done; echo "$n merged"; rm -r $T
