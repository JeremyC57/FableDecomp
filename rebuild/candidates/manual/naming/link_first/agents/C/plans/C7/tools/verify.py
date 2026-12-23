"""verify.py: end-to-end check of the hand-back: a clean copy of the worktree's rebuild/include + rebuild/src (ov2) takes blocks/headers.patch and blocks/rows/*.patch,
then every patched row is compiled there and compared with the landed object and Fable.exe -> data/verify.tsv.  verify.py setup | verify.py SECONDS"""
import sys,subprocess,glob,shutil,time; sys.path[:0]=['.','pylib']
from base import *
V2=ME+'/ov2'; OUT=ME+'/data/verify.tsv'
if sys.argv[1]=='setup':
    if os.path.exists(V2): shutil.rmtree(V2)
    os.makedirs(V2+'/rebuild')
    for n in os.listdir(ME+'/ov'):
        if n!='rebuild': os.symlink(W+'/'+n,V2+'/'+n)
    for n in os.listdir(W+'/rebuild'):
        if n in('include','src'): shutil.copytree(W+'/rebuild/'+n,V2+'/rebuild/'+n,symlinks=True)
        elif n!='build': os.symlink(W+'/rebuild/'+n,V2+'/rebuild/'+n)
    bad=[]
    for p in [ME+'/blocks/headers.patch']+sorted(glob.glob(ME+'/blocks/rows/*.patch')):
        r=subprocess.run(['patch','-p1','--binary','--no-backup-if-mismatch','-F0','-i',p],cwd=V2,capture_output=True,text=True,errors='replace')
        if r.returncode or 'offset' in r.stdout: bad.append((os.path.basename(p),r.stdout[:200]))
    open(OUT,'w').write('row\tverdict\tnote\n'); print('patches that do not apply cleanly:',bad); sys.exit()
import entries as EN, run, coffu, facts
run.bb.OV=V2; T0=time.time(); done={r['row'] for r in tsv(OUT)}; SD={r['home']:r for r in tsv(ME+'/data/sdd.tsv') if r['verdict']=='PROVEN'}; L=[os.path.basename(p)[:-6] for p in sorted(glob.glob(ME+'/blocks/rows/*.patch'))]
left=[a for a in L if a not in done]
for a in list(left):
    if time.time()-T0>float(sys.argv[1]): break
    src=V2+'/rebuild/src/compiled/'+ent[a]['Source'].replace('\\','/')
    if a in SD:
        o=ME+'/new/v_%s.obj'%a; ok,m=coffu.cc(src,o,coffu.flags_of(ent[SD[a]['includes']]),root=V2,toolset=ent[a].get('Compiler','')); f=coffu.funcs(o).get(SD[a]['P']) if ok else None
        if not f: v=('compile',m[-200:])
        else:
            e,tg=coffu.vs_retail(f,int(a,16),facts.X_); b=[s for s,ts in tg.items() for t in ts if run.FIN.get('%08x'%t,s)!=s]; v=('object',e) if e else ('names',' '.join(b)) if b else ('PROVEN','')
    else:
        fam=EN.R[a]['ops'].startswith('family') or a in('00a47ef0','00a61d20','009f0e30'); v=run.prove_(a,open(src,encoding='latin1',newline='').read().replace('\r\n','\n'),run.tasks(a),wide=not fam)
    open(OUT,'a').write('\t'.join((a,v[0],str(v[1]).replace('\n',' ').replace('\t',' ')))+'\n'); left.remove(a)
print(len(left),'left')
