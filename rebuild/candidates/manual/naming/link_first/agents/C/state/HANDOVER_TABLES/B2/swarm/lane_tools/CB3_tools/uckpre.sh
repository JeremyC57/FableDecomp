# uckpre.sh KIT: used differing copies in the objects of vtpre.sh (n/) that the HEAD objects (h/) do not have under the same name
source SCRATCH/lanes/CB3/ht.sh; cd $W; K=$1; V=$L/nv/vtp/$K
for x in n h; do D=$V/uk_$x; mkdir -p $D; rm -f $D/*; ls $V/$x/*.obj | while read f; do cp $f $D/$(basename $f); done; ls $D | sed 's/\..*//' | sort -u > $V/uk.rows; W=$W PYTHONPATH=$S/lanes/CB1/t FABLE_EXE=$FABLE_EXE python3 $S/lanes/CB1/t/usedcopies.py --all $D $V/uk.rows > $V/uk_$x.txt 2>&1; done
grep DIFF $V/uk_n.txt | cut -f1,2,7 | sed "s/?A0x[0-9a-f]*/?A0x/g" | sort > $V/a; grep DIFF $V/uk_h.txt | cut -f1,2,7 | sed "s/?A0x[0-9a-f]*/?A0x/g" | sort > $V/b; comm -23 $V/a $V/b | sed 's/^/NEWDIFF /'; grep -c NONAME $V/uk_n.txt | sed 's/^/NONAME lines: /'; echo UCKPREDONE $K
