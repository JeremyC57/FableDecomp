"""taken.py KIT [-ROW...]: names that KIT takes away (k/KIT/HAND.tsv) and that a landed row outside the kit still defines or references (orphan_check.py --symbols, the census of gate step 3d, on the kt head tree).
STOP: a draft object of the kit still defines the name too, as a copy that differs from the home: the builder stops there (first case 006b6e10, C_OPENTAB_5); LINE STAYS: the binding line only gets another witness.
-ROW leaves a row out (for a control run)."""
import os,re,subprocess,sys,glob,collections
L=os.environ['L'];S=os.environ['S'];K=sys.argv[1]; H=glob.glob(L+'/v12/one03/kt/head_*')[0]; out=S+'/cb1tmp/taken_'+K; os.makedirs(out,exist_ok=True)
drop={a[1:] for a in sys.argv[2:]}; kit=set(open(L+'/v12/%s.lst'%K).read().split()); m=L+'/k/%s/model.tsv'%K
if os.path.exists(m): kit|={l.split('\t')[0] for l in open(m).read().split('\n')[1:] if l}
kit-=drop; todo=collections.defaultdict(set)
for l in open(L+'/k/%s/HAND.tsv'%K):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[1]!=q[2] and re.fullmatch(r'[0-9a-f]{8}',q[3]): todo[q[1]].add(q[3])
open(out+'/names.txt','w').write('\n'.join(sorted(todo))+'\n')
r=subprocess.run([sys.executable,H+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py','--symbols',out+'/names.txt',out,out,'-','-']+sorted(kit),capture_output=True,text=True,cwd=H,env=dict(os.environ,FABLE_ROOT=H,FABLE_REPO=H,ORPHAN_JOBS='2'))
f=out+'/ORPHANS.tsv'
if not os.path.exists(f): sys.exit('no ORPHANS.tsv: '+(r.stdout+r.stderr)[-400:])
o=collections.defaultdict(list)
for l in open(f).read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>2: o[q[0]].append(q[1]+':'+q[2])
P=L+'/v12/'+open(L+'/k/%s/folder.txt'%K).read().strip()+'/obj/'; sys.path[:0]=[L+'/v12/one03/t']; from neqx import read; own=collections.defaultdict(list)
for a in sorted(kit):
    if os.path.exists(P+a+'.obj'):
        for y in read(P+a+'.obj')[1]:
            if y[0] in o and y[2]>0: own[y[0]].append(a)
n=0
for s in sorted(o):
    st=bool(own[s]); n+=st; print('STOP' if st else 'LINE STAYS',s[:110],'|',','.join(sorted(todo[s])),'| outside:',' '.join(sorted(o[s])[:6]),'| kit objects that define it:',' '.join(own[s][:6]) or '-')
print('# %d names leave, %d of them have a user outside the kit, %d stop'%(len(todo),len(o),n)); sys.exit(1 if n else 0)
