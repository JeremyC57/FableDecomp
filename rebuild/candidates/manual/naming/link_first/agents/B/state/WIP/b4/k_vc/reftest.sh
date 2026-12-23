#!/bin/bash
# the three step-6b tests of DIFFCOPY_REF.tsv (run after post.sh made pf/B_VECCLEAR_1/o): uses strongdef_check.py as sd.sh does, on throwaway kit copies
[ -n "$HAVE_WT" ] || { exec 9>/opt/fable_lane/p9_b4/wtree.lock; flock 9; }
source /opt/fable_lane/p9_b4.env; K=B_VECCLEAR_1; N=$S/codex_review/kits/$K; O=$S/p9_b4/pf/$K; cd $W; export FABLE_ROOT=$W
one() { # NAME KITCOPY
  git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; D=$S/p9_b4/k_vc/rt/$1; rm -rf $D; mkdir -p $D/lv $D/own_head
  for a in $(cat $N/rows.txt); do L=$D/lv/${a:0:2}/${a:2:2}/$a; mkdir -p $L; cp $O/o/$a.n.obj $L/$a.obj; cp $O/o/$a.h.obj $D/own_head/$a.obj; done
  cp -r $2/stage/rebuild/. $W/rebuild/; python3 $S/p9_b4/k_le/tabs.py $2
  CENSUS_CACHE=$S/census/cache flock /opt/fable_lane/orphan.lock nice -n 10 python3 $LT/coordinator/kit/strongdef_check.py $2 $D $(cat $N/rows.txt) > $D/sd.log 2>&1; echo "== $1 rc=$?"; grep -i 'referenced\|DIFFCOPY\|0041E6D3\|clash' $D/sd.log | cut -c1-330; }
R=$S/p9_b4/k_vc/rt; rm -rf $R; mkdir -p $R/kits; for t in T1 T2 T3a T3b; do mkdir -p $R/kits/$t; cp -r $N $R/kits/$t/$K; done
rm $R/kits/T2/$K/DIFFCOPY_REF.tsv
python3 - $R/kits <<'P'
import sys,re
R=sys.argv[1]; p=R+'/T3a/B_VECCLEAR_1/DIFFCOPY_REF.tsv'; L=open(p).read().splitlines(); q=L[1].split('\t'); q[1]='0042b707'; open(p,'w').write('\n'.join([L[0],'\t'.join(q)]+L[2:])+'\n')   # a row without such a copy at HEAD
P
H=rebuild/include/stlport/fable_containers.h; mkdir -p $R/kits/T3b/$K/stage/rebuild/include/stlport
python3 - $W/$H $R/kits/T3b/$K $H <<'P'
import sys,hashlib
b=open(sys.argv[1],'rb').read(); a=b'size_t size() const { ptrdiff_t n=0; for(const_iterator first=begin(),last=end();first!=last;++first) ++n; return n; }'; assert b.count(a)==1
c=b.replace(a,a.replace(b'return n;',b'return n+(n>>30);')); open(sys.argv[2]+'/stage/'+sys.argv[3],'wb').write(c)
open(sys.argv[2]+'/FILES.tsv','a').write('\t'.join([sys.argv[3],hashlib.sha1(c).hexdigest(),str(c.count(b'\n')),'stage/'+sys.argv[3],'replace',hashlib.sha1(b).hexdigest()])+'\n')
P
for t in T1 T2 T3a T3b; do one $t $R/kits/$t/$K; done
git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming
