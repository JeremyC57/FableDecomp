#!/bin/bash
# own12D.sh split|stage : row 008fc430, whose three data names change together with the offset (DATA_ADDEND.tsv, R-B2-1). respell_batch has no support for it (EXTRA_RULES "DATA_ADDEND rows in the build step").
# split: takes the row out of the builder's inputs; stage: after the build, agent_tools/CX1/handown.py stages it, then its test, its objects and the table lines
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; A=008fc430; X=$S/lanes/ED2/kit_C_ONE_12D; O=$X/own; D=$S/codex_review/kits/C_ONE_12D; export A X O D N; T=$S/wt_ed2/tools/decomp_pipeline/linux_lane/lane_tools
if [ "$1" = split ]; then python3 $S/keep/ED6/desc3.py 12D; mkdir -p $O/src; cp $N/w/12D/rebuild/src/compiled/*/*/*_$A.cpp $O/src/$A.cpp; python3 - <<'P'
import os,re
X,O,A=(os.environ[k] for k in 'XOA')
t=open(X+'/edits.patch','rb').read(); q=re.split(rb'(?m)^(?=diff --git )',t); k=[x for x in q if A.encode() not in x.split(b'\n',1)[0]]; assert len(q)-len(k)==2,len(q)-len(k); open(X+'/edits.patch','wb').write(b''.join(k))
H=open(X+'/HAND.tsv').read().splitlines(1); own=[l for l in H if l.startswith(A)]; assert len(own)==3; open(X+'/HAND.tsv','w').writelines(l for l in H if not l.startswith(A))
open(O+'/DATA_ADDEND.tsv','w').write('old\tnew\n'+''.join('\t'.join(l.split('\t')[1:3])+'\n' for l in sorted(own)))
self_='??$UpdateScan@$$CBVCWorldMap@@@CPhysicsForceModelBase@NCameraModes@@IAEXAAVCPhysicsCollisionPointsObject@1@ABVCWorldMap@@ABVC3DVector@@JM@Z'; open(O+'/HANDOWN.in','w').write('\t'.join((A,self_,self_))+'\n')
p=X+'/C_ONE_12D.tsv'; L=open(p).read().splitlines(1); out=[]
for l in L:
    q=l.rstrip('\n').split('\t')
    if A in q[6].split(','):
        r=[x for x in q[6].split(',') if x!=A]; print('table line',q[0],'owners left',r)
        if not r: continue
        q[6]=','.join(r); l='\t'.join(q)+'\n'
    out.append(l)
open(p,'w').writelines(out); print('split: patch, HAND, table without',A)
P
else mkdir -p $O/_work; cp $D/_work/head_pairs.json $O/_work/; cd $S/wt_ed2; export W=$S/wt_ed2 FABLE_ROOT=$S/wt_ed2; python3 $T/link_first/agent_tools/CX1/handown.py $O $D || exit 1; python3 - <<'P'
import os,glob,hashlib,subprocess,shutil
D,N,A=(os.environ[k] for k in 'DNA'); W=os.environ['W']+'/'
s=glob.glob(N+'/w/12D/rebuild/tests/*/*/*_%s_test.cpp'%A)[0]; r=s[s.index('rebuild/tests'):]; d=open(s,'rb').read(); h=subprocess.check_output(['git','-C',W,'show','HEAD:'+r]); os.makedirs(os.path.dirname(D+'/stage/'+r),exist_ok=True); open(D+'/stage/'+r,'wb').write(d)
sha=lambda b: hashlib.sha1(b).hexdigest(); open(D+'/FILES.tsv','a').write('\t'.join((r,sha(d),str(d.count(b'\n')+(not d.endswith(b'\n'))),'stage/'+r,'replace',sha(h)))+'\n')
shutil.copy(N+'/w/12D/on/obj/%s.obj'%A,D+'/_work/obj/%s.new.obj'%A); shutil.copy(N+'/w/12D/oh/obj/%s.obj'%A,D+'/_work/obj/%s.head.obj'%A)
L=[l.rstrip('\n').split('\t') for l in open(W+'rebuild/oracles/reloc_bindings.tsv') if l.startswith(('?g_XAxis@@','?g_YAxis@@','?g_ZAxis@@'))]; assert len(L)==3 and all(q[2]==A for q in L),L
T=open(D+'/TABLE_CHANGES.tsv').read(); open(D+'/TABLE_CHANGES.tsv','a').write(''.join('\t'.join(('delete',q[0],q[1],q[2],'C_ONE_12D: the row reads UnitSet (0x013893AC) with its offset now (DATA_ADDEND.tsv); no other row binds the name'))+'\n' for q in L if 'delete\t'+q[0] not in T))
P
python3 $S/keep/ED6/tab12D.py; python3 $S/keep/ED6/left12D.py; python3 $S/keep/ED6/stagetest.py 12D 009a0b30 0056e866 008fadb0
fi
