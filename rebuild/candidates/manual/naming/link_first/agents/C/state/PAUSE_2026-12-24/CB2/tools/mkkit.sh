# mkkit.sh KITNAME WORKDIR ROW... : prep + apply + build of an opt-in kit (rows keep their own names: HAND identity lines)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; cd $W
K=$1; D=$2; shift 2; rm -rf $D; mkdir -p $D
git checkout -q -- rebuild; [ -z "$(git status --porcelain -- rebuild)" ] || { echo dirty; exit 1; }
python3 - $D $K "$@" <<'PY'
import sys,os
sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP
D,K,*rows=sys.argv[1:]; ent=CP.catalog('.'); P,m=CP.pairs('.',os.environ['CENSUS_CACHE'],addrs=set(rows),ent=ent)
assert not m,m
with open(D+'/%s.tsv'%K,'w') as f, open(D+'/HAND.tsv','w') as h:
    f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); h.write('owner\told\tnew\ttarget\n')
    for a in rows:
        s=P[a+'#self']; assert s,a
        f.write('\t'.join((a,'CB2','self','self','hand_port',s,a,''))+'\n'); h.write('\t'.join((a,s,s,a))+'\n')
PY
RB=$LT/naming_batch/respell_batch.py
nice -n 10 python3 $RB prep $D/$K.tsv $D/$K || exit 1
python3 ${APPLY:-$L/tools/apply_ptr.py} "$@" || exit 1
nice -n 10 python3 $RB build $D/$K.tsv $D/$K --hand $D/HAND.tsv --kit-id $K ${BOPT:-} || exit 1
