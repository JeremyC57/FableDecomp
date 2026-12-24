"""rebase_t.py OLD NEW : three-way update of the trial tree $L/t (rebuild/src, rebuild/include, rebuild/tests when it is a real folder) from commit OLD to NEW; conflicts are listed and written with markers"""
import subprocess as S,sys,os,tempfile
old,new=sys.argv[1:]; T=os.environ['W']; g=lambda *a:S.run(['git',*a],capture_output=True)
R=g('diff','--no-renames','--name-status',old,new,'--','rebuild/src','rebuild/include').stdout.decode().split('\n'); n=dict(take=0,same=0,merged=0,conflict=0,rm=0)
for l in filter(None,R):
    s,f=l.split('\t'); p=T+'/'+f; o=open(p,'rb').read() if os.path.exists(p) else None
    b=g('show',old+':'+f).stdout if s!='A' else None; t=g('show',new+':'+f).stdout if s!='D' else None
    if o==t: n['same']+=1; continue
    if t is None:
        if o==b: os.remove(p); n['rm']+=1
        else: print('KEPT but deleted upstream',f)
        continue
    if o==b: os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'wb').write(t); n['take']+=1; continue
    fs=[]
    for d in (o or b'',b or b'',t):
        h=tempfile.NamedTemporaryFile(delete=False); h.write(d); h.close(); fs.append(h.name)
    r=S.run(['git','merge-file','-p','-L','ours','-L','base','-L','theirs',*fs],capture_output=True); [os.unlink(x) for x in fs]
    if r.returncode==0: n['merged']+=1; print('merged',f)
    else: n['conflict']+=1; print('CONFLICT',f)
    open(p,'wb').write(r.stdout)
print(n)
