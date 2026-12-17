#!/bin/bash
# probe.sh ADDR : compile edited caller row ADDR to a_ADDR, leaf compare with h_ADDR, every changed/new GetDef copy against its home
S=/tmp/claude-0/s/998039617953/scratchpad; D=$S/p4c/dm2; O=$D/o; cd $D; a=$1
./cc.sh $a $O/a_$a.obj >/dev/null; [ -f $O/a_$a.obj ] || { echo "$a COMPILE_FAIL"; tail -5 $O/a_$a.obj.log; exit 1; }
f=$(ls $S/wt_p4c8/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp); L=$(grep -m1 "^// Leaf:" $f | awk '{print $3}')
echo "$a LEAF $(./cmp.sh "$L" $O/h_$a.obj $O/a_$a.obj | grep -o 'IDENTICAL\|DIFFERENT')"
python3 chg.py $O/h_$a.obj $O/a_$a.obj | grep -v "^CHG $L\b" | while read k sym rest; do
  case "$sym" in '??$GetDef@'*) ;; *) echo "  $k $sym $rest"; continue;; esac
  h=$(awk -F'\t' -v s="$sym" '$1==s{print $2}' homes.tsv)
  if [ -z "$h" ]; then hf=$(grep -rlF "// Leaf: $sym" $S/wt_p4c8/rebuild/src/compiled | head -1); [ -n "$hf" ] && h=$(basename $hf .cpp | sed 's/.*_//'); [ -n "$h" ] && { [ -f $O/h_$h.obj ] || ./cc.sh $h $O/h_$h.obj >/dev/null; printf '%s\t%s\n' "$sym" "$h" >> homes.tsv; }; fi
  [ -z "$h" ] && { echo "  $k NOHOME $sym"; continue; }
  echo "  $k home=$h $(./cmp.sh "$sym" $O/h_$h.obj $O/a_$a.obj | grep -o 'size[^v]*\|IDENTICAL\|DIFFERENT' | tr '\t\n' '  ') $sym"
done
# unchanged GetDef copies that still differ from home
python3 - $O/a_$a.obj <<'PY' | while read sym; do h=$(awk -F'\t' -v s="$sym" '$1==s{print $2}' homes.tsv); [ -n "$h" ] && [ "$h" != "$a" ] && { r=$(./cmp.sh "$sym" $O/h_$h.obj $O/a_$a.obj | grep -o 'IDENTICAL\|DIFFERENT'); echo "  COPY home=$h $r $sym"; }; done
import sys,struct
d=open(sys.argv[1],'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); strt=symp+nsym*18; i=0
while i<nsym:
    o=symp+i*18; r=d[o:o+8]
    if r[:4]==b'\0\0\0\0':
        off=struct.unpack_from('<I',r,4)[0]; e=d.index(b'\0',strt+off); n=d[strt+off:e].decode('latin1')
    else: n=r.rstrip(b'\0').decode('latin1')
    val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',d,o+8)
    if cls==2 and sec>0 and n.startswith('??$GetDef@'): print(n)
    i+=1+naux
PY
