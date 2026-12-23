"""nohpre.py kNN OBJBASE : before a build, gate step 5's question on the trial objects OBJBASE/{n,h}: pick-any copies without a known address that the leaf reaches (vftables included) in the new object and not in HEAD's.
Names of the kit's own homes (HAND.tsv) are left out. Grades with pk_all.py as tools/step5.sh does (tree W)."""
import sys,glob,re,os,subprocess
P='LANEROOT/p9_b6/'; k,B=sys.argv[1:3]; W=os.environ.get('W',P+'wt3'); T=W+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py'; NH=W+'/rebuild/oracles/nohome_copies.tsv'
H=[l.split('\t') for l in open(P+k+'/HAND.tsv').read().split('\n')[1:] if l]; S={q[0]:q for q in H if q[0]==q[3]}; own={q[2] for q in H}
RL={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'/rebuild/oracles/self_symbols.tsv') if '\t' in l}
def rd(o,a,leaf):
    r=subprocess.run(['nice','-n','15','python3','-I','-B',T,o,a,'--leaf='+leaf,'--tsv','--nohome='+NH,'--reach-vtables'],capture_output=True,text=True,cwd=W); q=[l.split('\t') for l in r.stdout.split('\n')]
    if '# leaf ' not in r.stdout: print(a,'no leaf',leaf[:80],r.stderr[-120:])
    return {(x[0],x[-1]) for x in q if len(x)>8 and (x[0]=='NOADDR' or x[0].startswith('NOHOME_')) and x[4]=='pickany' and (x[7]=='y' or x[8]=='y')}
n=0; A=sys.argv[3:] or sorted(os.path.basename(p)[:8] for p in glob.glob(P+k+'/thin/*.cpp')); B=os.path.abspath(B)
for a in A:
    q=S.get(a); new=q[2] if q else RL.get(a); old=q[1] if q else RL.get(a)
    if not new: print(a,'no self'); continue
    h={s for _,s in rd(f'{B}/h/{a}.obj',a,old)}
    for g,s in sorted(rd(f'{B}/n/{a}.obj',a,new)):
        if s not in h and s not in own: n+=1; print(a,'GAINED reached',g,'| booked' if g=='NOHOME_EQ' else '| TO BOOK',s[:200])
print('nohpre:',len(A),'rows',n,'gained')
