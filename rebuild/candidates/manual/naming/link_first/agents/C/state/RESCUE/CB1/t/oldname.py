"""oldname.py TOKEN PTLIST: census entries (HEAD text) of all rows outside the list in which TOKEN stands in a symbol: owner, symbol, address"""
import os,re,sys,subprocess,hashlib
R='origin/FullDecomp-C'; W=os.environ['W']; C=os.environ['CENSUS_CACHE']; tok=sys.argv[1]; K={l.split()[0] for l in open(sys.argv[2]) if l.strip()}
blob={}
for l in subprocess.run(['git','-C',W,'ls-tree','-r',R,'rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',l)
    if m: blob[m[1]]=l.split()[2]
files={}
for x in os.listdir(C):
    p=x.split('.')
    if len(p)==3: files.setdefault(p[0],[]).append(x)
n=miss=0
g=subprocess.Popen(['git','-C',W,'cat-file','--batch'],stdin=subprocess.PIPE,stdout=subprocess.PIPE)
for a in sorted(blob):
    if a in K: continue
    hit=[x for x in files.get(a,[]) if tok.encode() in open(C+'/'+x,'rb').read()]
    if a not in files: miss+=1; print('no entry',a); continue
    if not hit: continue
    g.stdin.write((blob[a]+'\n').encode()); g.stdin.flush(); h=g.stdout.readline().split(); d=g.stdout.read(int(h[2])); g.stdout.read(1); x='%s.%s.tsv'%(a,hashlib.sha1(d).hexdigest())
    if x not in hit: print(a,'HEAD text has no hit' if x in files[a] else 'NO ENTRY FOR HEAD TEXT'); continue
    for l in open(C+'/'+x,errors='replace'):
        if tok in l: print(a,l.rstrip('\n')[:230]); n+=1
print('lines',n,'rows without an entry',miss)
