# chain.py KIT.. : thin rows of a kit (and landed ones outside it) that include the file of a row that is itself a thin row of the kit
import re,sys,os,glob
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2/r/'
F={re.search(r'([0-9a-f]{8})\.cpp',l)[1]:l.strip() for l in open(L+'files.txt') if re.search(r'([0-9a-f]{8})\.cpp',l)}
def par(t):
    c=[l for l in t.splitlines() if l.strip() and not l.strip().startswith('//')]; m=re.match(r'\s*#\s*include\s*"\.\./src/compiled/\S*?([0-9a-f]{8})\.cpp"',c[0]) if len(c)==1 else None
    return m[1] if m else None
H={}
for a,f in F.items():
    p=S+'/wt_cb2_h/'+f
    if os.path.exists(p) and os.path.getsize(p)<6000:
        q=par(open(p,encoding='latin-1').read())
        if q: H[a]=q
for K in sys.argv[1:]:
    rows=open(L+K+'/in.txt').read().split(); T={a:par(open(L+K+'/e/%s.cpp'%a,encoding='latin-1').read()) for a in rows}
    for a in rows:
        if T[a] and T.get(T[a]): print(K,a,'->',T[a],'->',T[T[a]],'(kit row)')
    for a,q in H.items():
        if a not in T and T.get(q): print(K,a,'->',q,'->',T[q],'(outside)')
