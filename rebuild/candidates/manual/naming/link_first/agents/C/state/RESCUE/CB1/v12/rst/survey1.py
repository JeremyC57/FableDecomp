import os,re,subprocess
R=os.environ['L']+'/v12/rk/'; W=os.environ['W']; os.chdir(W); g=lambda *a:subprocess.run(['git']+list(a),capture_output=True,text=True).stdout
ls=g('ls-files','rebuild/src/compiled','rebuild/tests').split(); src={}; tst={}
for p in ls:
    m=re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',p)
    if m: (tst if m[2] else src)[m[1]]=p
allr={}
for k in ('sim','qd','ip3','bill','sh'):
    rows=re.findall(r'\b[0-9a-f]{8}\b',open(R+k+'_all.txt').read()); print('=====',k,len(rows))
    pt=open(R+k+'.patch').read(); parts=re.split(r'(?m)^(?=diff --git )',pt); parts=[x for x in parts if x.startswith('diff')]; F={}
    for x in parts: F[re.search(r'^diff --git a/(\S+) ',x)[1]]=x
    for a in rows:
        allr.setdefault(a,[]).append(k)
        ch=g('log','--oneline','fbdbb63ea5..HEAD','--',src.get(a,'nix')).strip().splitlines()
        f=src.get(a); inp=f in F; ok=''
        if inp:
            open(R+'one.patch','w').write(F[f]); r=subprocess.run(['git','apply','--check',R+'one.patch'],capture_output=True,text=True); ok='applies' if r.returncode==0 else 'FAILS'
        print(a,'patch' if inp else 'NOPATCH',ok,'| changed:' if ch else '| unchanged','; '.join(c[:110] for c in ch))
    for f,x in F.items():
        if 'src/compiled' in f and re.search(r'_([0-9a-f]{8})\.cpp$',f)[1] in rows: continue
        open(R+'one.patch','w').write(x); r=subprocess.run(['git','apply','--check',R+'one.patch'],capture_output=True,text=True); ch=g('log','--oneline','fbdbb63ea5..HEAD','--',f).strip().splitlines()
        print('  OTHER',f,'applies' if r.returncode==0 else 'FAILS '+r.stderr.strip().splitlines()[0][:120],'|',len(ch),'; '.join(c[:80] for c in ch[:4]))
print({a:v for a,v in allr.items() if len(v)>1})
