# after.sh KIT : after a clean build: changed instructions for the sample, the kit's tests with the builder's objects, the new tests with the head's own objects. Every run works in a new folder; nothing is removed
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; export N W KEEP S; k=$1; D=w/UN/$k; n=${k##*_}; r=$(date +%H%M%S); A=$D/t4_$r; B=$D/th_$r
W=$W bash $S/keep/ED2/restore.sh > /dev/null; K=$S/codex_review/kits/$k; O=$K/_work/obj; [ -d $O ] || O=$S/lanes/ED2/work_$k/obj
mkdir -p $A/on $B/on; cp -r $D/ts3/rebuild $A/; cp -r $D/ts3/rebuild $B/
for a in $(cat $K/rows.txt); do cp $O/$a.new.obj $A/on/$a.obj; cp $O/$a.head.obj $B/on/$a.obj; f=$(cd $W; ls rebuild/tests/${a:0:2}/${a:2:2}/*_${a}_test.cpp); [ -f $A/$f ] || { mkdir -p $A/$(dirname $f); cp $W/$f $A/$f; }; done
bash w/T14/t.sh $A $(cat $K/rows.txt) | grep -v "^   Z:" | cut -c1-300 > $D/tests_run.txt; tail -1 $D/tests_run.txt
bash w/T14/t.sh $B $(awk -F'\t' '$6=="new"{print $1}' $D/TESTS.tsv) | grep -v "^   Z:" | cut -c1-260 > $D/tests_head.txt; tail -1 $D/tests_head.txt
t0=$(date +%s); bash w/UN/mutall.sh $A $D/sample; echo "changed $(( $(date +%s)-t0 ))" >> w/UN/$k.times; { printf 'row\tfunction\toffset\tinstruction\tchange\tresult\n'; cat $(sed "s#.*#$A/var_&.tsv#" $D/sample); } > $D/changes.tsv
KIT=$k $PY -B $S/keep/ED6/F7/cmpobj.py > $D/copies.txt; $PY -B w/UN/copies7.py $k w/UN/o$n > w/UN/$k.copies7.txt; echo "AFTER END $k"
