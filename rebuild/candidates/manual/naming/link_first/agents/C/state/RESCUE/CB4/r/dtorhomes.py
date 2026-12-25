"""dtorhomes.py KIT...: destructor homes the kit's ??_G rows call: landed name, strong/pick-any, wanted name, in kit?"""
import sys,re,subprocess,struct,glob,csv
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4/'
import os
sys.path.insert(0,L+'r')
fs={f[-12:-4]:f for f in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()}
exe=next(p for p in (os.environ.get('FABLE_EXE',''),S+'/Fable.exe',S+'/exe/Fable.exe') if p and os.path.exists(p)) if any(os.path.exists(p) for p in(os.environ.get('FABLE_EXE',''),S+'/Fable.exe',S+'/exe/Fable.exe')) else sys.exit('no exe')
d=open(exe,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    r=a-0x400000
    for vs,va,rs,rp in sec:
        if va<=r<va+max(vs,rs): return d[rp+r-va:rp+r-va+k]
leaf={}
def lf(a):
    if a not in leaf: leaf[a]=(re.search(r'^// Leaf: *(\S+)',open(fs[a],errors='replace').read(),re.M) or [0,'?'])[1] if a in fs else 'NOT LANDED'
    return leaf[a]
ss={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
for K in sys.argv[1:]:
    rows=open(L+'in/'+K+'/rows.txt').read().split()
    for a in rows:
        s=open(f'{L}in/{K}/src/{a}.cpp').read(); m=re.search(r'^// Leaf: *(\?\?_G(\S+)@@UAE\S+)',s,re.M)
        if not m: continue
        v=int(a,16); b=rd(v,16); i=b.find(b'\xe8'); 
        if i<0: print(K,a,m[1],'no call'); continue
        t=(v+i+5+struct.unpack('<i',b[i+1:i+5])[0])&0xffffffff; h=f'{t:08x}'; w='??1'+m[2]+'@@'
        have=ss.get(h) or lf(h)
        if have.startswith(w): continue
        print(K,a,m[1],'->',h,'landed' if h in fs else 'NOT LANDED',have,'IN KIT' if h in rows else '')
