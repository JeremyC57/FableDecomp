cd /opt/fable_lane/p9_b6; a=$1; shift; i=0
while read -r c; do i=$((i+1)); python3 - $a "$c" <<'P'
import sys
t=open('/opt/fable_lane/p9_b6/k56/c/%s.cpp'%sys.argv[1]).read(); k='#define FABLE_RETAIL_CIVCOUNTEDPOINTER\n'; assert t.count(k)==1
open('/opt/fable_lane/p9_b6/k56/w/c_%s.cpp'%sys.argv[1],'w').write(t.replace(k,k+''.join('#define FABLE_RETAIL_%s\n'%m for m in sys.argv[2].split())))
P
echo "$c => $(bash k56/tr.sh k56/w/c_$a.cpp $a </dev/null)"; done
