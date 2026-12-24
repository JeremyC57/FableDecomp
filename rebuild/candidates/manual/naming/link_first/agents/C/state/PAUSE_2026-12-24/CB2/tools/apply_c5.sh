# apply_c5.sh GROUP... : blocks + row patches of plan C5 for the groups, into $W
P=/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/C/plans/C5; cd $W
for g in "$@"; do
 for h in $(awk -F'\t' -v g=$g '$1==g&&$2=="auto_header"{print $3}' $P/EDITS.tsv | sort -u); do c=$(basename $h .h); if [ -f $P/blocks/$c.diff ]; then git diff --quiet -- $h && { patch -p1 -s -i $P/blocks/$c.diff || echo "FAIL $c"; }; elif [ -f $P/blocks/new/$c.h ]; then cp $P/blocks/new/$c.h rebuild/include/engine/; else echo "NOBLOCK $h"; fi; done
 for a in $(awk -F'\t' -v g=$g '$1==g&&$2=="auto_text"{print $3}' $P/EDITS.tsv | sort -u); do [ -f $P/rows/$a.patch ] && { patch -p1 -s --binary -i $P/rows/$a.patch || echo "FAIL $a"; } || echo "NOPATCH $a"; done; done
find rebuild \( -name '*.orig' -o -name '*.rej' \) -newer $L/STATE.md
git status --porcelain | awk '{print $1}' | sort | uniq -c
