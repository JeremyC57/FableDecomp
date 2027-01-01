# abl.sh : each switch of C_CARRAY_1 left out (and the inline_depth(1) block), per variant the functions that are not equal to Fable.exe
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6
for x in $(grep -h '^#define FABLE_' <(diff $S/lanes/ED2/snap/rebuild/src/compiled/00/af/*_00afcc30.cpp w/CARRAY1/rebuild/src/compiled/00/af/*_00afcc30.cpp | sed 's/^> //') | awk '{print $2}') DEPTH; do
 rm -rf w/CAX; mkdir w/CAX; cp -r w/CARRAY1/rebuild w/CARRAY1/rows w/CAX/; if [ $x = DEPTH ]; then python3 - <<'P'
p='w/CAX/rebuild/include/engine/CArray.h'; t=open(p,encoding='latin1',newline='').read(); i=t.index('FABLE_RETAIL_CARRAY_LONG_GROWTH)\n'.replace('\n','\r\n' if '\r\n' in t else '\n')); assert t[i:].count('#pragma inline_depth(1)')==1; open(p,'w',encoding='latin1',newline='').write(t[:i]+t[i:].replace('#pragma inline_depth(1)','').replace('#pragma inline_depth()',''))
P
 else sed -i "/^#define $x\b/d" w/CAX/rebuild/src/compiled/*/*/*.cpp; fi
 bash $K/L1/tc.sh w/CAX > /dev/null 2>&1; python3 $K/L3/own.py w/CAX -v > w/CAX/own.txt; echo "$x: $(for a in 00afcc30 00b03ca0 00b1f200; do printf '%s own %s, copies not equal: %s; ' $a "$(grep "^$a strong.* $a " w/CAX/own.txt | awk '{print $4,$6}')" "$(grep "^$a copy" w/CAX/own.txt | grep -v 'EQUAL targets ok' | awk '{print $5"("$4","$3")"}' | tr '\n' ' ')"; done)"
done
