# tabmk.py ROWFILE OUTDIR: A's drafts RS2/rows/<row>.cpp brought onto the newest FullDecomp text (three-way merge over ef54e71a97, RS2's base). OUTDIR/<row>.cpp; prints rows that conflict or have no draft
import os,sys,subprocess,glob
W=os.environ['L']+'/../../wt_cb3'; g=lambda *a:subprocess.run(['git','-C',W]+list(a),capture_output=True).stdout
B='ef54e71a97'; H='origin/FullDecomp-C'; O=sys.argv[2]; os.makedirs(O,exist_ok=True); bad=[]; same=0
path={p[-12:-4]:p for p in g('ls-tree','-r','--name-only',H,'rebuild/src/compiled').decode().split('\n') if p.endswith('.cpp')}
pb={p[-12:-4]:p for p in g('ls-tree','-r','--name-only',B,'rebuild/src/compiled').decode().split('\n') if p.endswith('.cpp')}
R=open(sys.argv[1]).read().split(); N=lambda b:b.replace(b'\r\n',b'\n')
for r in R:
    d=os.environ['RS']+f'/RS2/rows/{r}.cpp'
    if not os.path.exists(d): bad.append((r,'no draft')); continue
    if r not in pb or r not in path: bad.append((r,'no base')); continue
    h,b,n=N(g('show',H+':'+path[r])),N(g('show',B+':'+pb[r])),N(open(d,'rb').read())
    if h==b: same+=1; out=n; rc=0
    else:
        f=[f'{O}/_{x}' for x in 'hbn']
        for p,t in zip(f,(h,b,n)): open(p,'wb').write(t)
        x=subprocess.run(['git','merge-file','-p',*f],capture_output=True); out=x.stdout; rc=x.returncode
    if rc: bad.append((r,f'{rc} conflicts')); open(f'{O}/{r}.conf','wb').write(out); continue
    open(f'{O}/{r}.cpp','wb').write(out)
print(len(R),'rows',same,'unchanged since the base',len(bad),'left'); [print(*b) for b in bad]
