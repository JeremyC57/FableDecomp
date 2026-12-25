# emitter.py: landed rows whose own function is a ??_G/??_E (or another function) and that define a constructor with an EMPTY body and no include of the constructor's unit; with the landed address of that constructor
import os,re,glob
W=os.environ['W']; SS={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and q[1].startswith('??0') : SS.setdefault(q[1],[]).append((q[0],q[2]))
byc={}
for s,a in SS.items():
    m=re.match(r'\?\?0(.*?)@@(.*)$',s); byc.setdefault('::'.join(reversed(m[1].split('@'))) if not m[1].startswith('?$') else m[1],[]).append((s,a))
n=0
for f in sorted(glob.glob(W+'/rebuild/src/compiled/*/*/*.cpp')):
    t=open(f,encoding='latin1').read(); a=f[-12:-4]
    code=re.sub(r'//[^\n]*','',t)
    for m in re.finditer(r'^(?:[ \t]*(?:inline|template\s*<[^>]*>)\s*)*((?:\w+::)*?)(\w+)::\2\s*\(([^()]*(?:\([^()]*\))?[^()]*)\)\s*(:[^{};]*)?\{\s*\}',code,re.M):
        cl=m[1]+m[2]; note='TU emitter' in t or 'emitter' in t.lower()
        lf=re.search(r'^//\s*Leaf:\s*(\S+)',t,re.M); lf=lf[1] if lf else ''
        if lf.startswith('??0'): continue
        r=[(x,s) for s,A in byc.get(cl,[]) for x,_ in A]
        print('\t'.join([a,lf[:70],cl,' '.join(m[3].split())[:60],'init' if m[4] else '-','note' if note else '-',' '.join('%s=%s'%(x,s) for x,s in r) or 'no landed constructor'])); n+=1
