# mktabs.sh: KIT.tsv and HAND.tsv of C_HEROEXP_1 from the drafts
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $L/v12/he
python3 own.py $(cat all.lst) > $L/pm/own_he.out 2>&1; echo "not equal: $(grep -vc EQUAL $L/pm/own_he.out)"; python3 $L/t/rawname.py he $L/v12/he/all.lst > $L/pm/rawname_he.out 2>&1; python3 headl.py; bash hand.sh $L/v12/he/all.lst > handrun.out 2>&1
python3 - <<'E'
import os
L=os.environ['L']; D=L+'/v12/he/'; K='C_HEROEXP_1'; rows=open(D+'all.lst').read().split(); H=[]; S={}
for l in open(D+'handrun.out'):
    q=l.rstrip('\n').split('\t')
    if len(q)!=4: print('??',l.strip()[:160]); continue
    if '?A0x' in q[1]: continue            # the same name; only the hash of the anonymous namespace differs with the folder
    H.append(l)
    if q[0]==q[3]: S[q[0]]=q[2]
S['00789d90']='?GetAccuracyPercentageFromThingAtBuildUpTime@?A0xdc9bdd76@@YIMABVCThing@@V?$CDefPointer@$$CBVCHeroCombatDef@@@@M@Z'
open(L+'/k/'+K+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join(H))
with open(L+'/k/'+K+'/KIT.tsv','w') as f:
    f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
    for a in rows: f.write('\t'.join([a,K,'self','self','hand_port',S[a],a,''])+'\n')
print(len(rows),len(H))
E
