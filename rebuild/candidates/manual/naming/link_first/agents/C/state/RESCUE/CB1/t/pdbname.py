"""pdbname.py FOLDER... : every draft of v12/FOLDER/src: the PDB files that its "// Name:" line claims against a raw search of its full Leaf symbol (IAE/AAE/QAE/MAE access letters taken as equal)"""
import os,re,sys
S=os.environ['S'];L=os.environ['L'];P=('Ego_r','FableWin','Ego_d');B={}
for p in P:
    B[p]=set(re.findall(rb'\?[A-Za-z0-9_@?$]{6,}',open(S+'/pdb/debug tlc/'+p+'.pdb','rb').read()))
ac=re.compile(rb'@@[A-Z](AE|BE|AX)')
N={p:{ac.sub(rb'@@#\1',x) for x in B[p]} for p in P}
for f in sys.argv[1:]:
    for x in sorted(os.listdir(f'{L}/v12/{f}/src')):
        if not x.endswith('.cpp'): continue
        t=open(f'{L}/v12/{f}/src/{x}',encoding='latin-1').read(); m=re.search(r'// Leaf: (\S+)',t); n=re.search(r'// Name: ([^\n]*)',t)
        if not m or not n: print(f,x,'no Leaf or Name'); continue
        q=m[1].encode(); h={p for p in P if q in B[p]}; g={p for p in P if ac.sub(rb'@@#\1',q) in N[p]}
        c=set() if re.match(r'no PDB',n[1]) else {p for p in P if p in n[1].split('. ')[0]} if False else {p for p in P if p in n[1]}
        if c-g or (g-c): print(f,x[:8],'claims',sorted(c),'exact',sorted(h),'other access',sorted(g-h),m[1][:110],'|',n[1][:140])
