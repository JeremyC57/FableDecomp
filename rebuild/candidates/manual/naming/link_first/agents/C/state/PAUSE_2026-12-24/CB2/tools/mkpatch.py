"""mkpatch.py OLD NEW [ADDR|FILE...] : patch of the trial tree for the files of OLD plus the named rows/files; prints what is new / changed / lost against OLD. New files: git add -N first (done here)."""
import sys,os,re,glob,subprocess
os.chdir(os.environ['L']+'/t'); old,new=sys.argv[1:3]
def sp(t):
    d={}
    for b in re.split(r'(?m)^(?=diff --git )',t):
        if b.strip(): d[b.split()[3][2:]]=[l for l in b.split('\n') if l[:1] in '+-' and l[:3] not in('+++','---')]
    return d
O=sp(open(old).read()) if old!='-' else {}; F=set(O)
for x in sys.argv[3:]: F.add(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%x)[0] if re.fullmatch('[0-9a-f]{8}',x) else x)
for f in F:
    if subprocess.run(['git','cat-file','-e','HEAD:'+f],capture_output=True).returncode: subprocess.run(['git','add','-N',f],check=True)
K=[f for f in F if f.startswith('rebuild/tests/') and not os.path.exists(f)]   # tests are partly absent from the trial tree: their old block stays
OB={b.split()[3][2:]:b for b in re.split(r'(?m)^(?=diff --git )',open(old).read()) if b.strip()} if old!='-' else {}
t=subprocess.run(['git','diff','HEAD','--']+sorted(F-set(K)),capture_output=True,text=True,check=True).stdout+''.join(OB[k] for k in K if k in OB); N=sp(t); open(new,'w').write(t)
print('files',len(N),'\nnew',[os.path.basename(k) for k in N if k not in O],'\nchanged',[os.path.basename(k) for k in N if k in O and O[k]!=N[k]],'\nlost',[k for k in F if k not in N])
