# revinc2.py <header rel>: landed row sources AND tests that include the header directly, through rebuild/include headers, or through an
# included .cpp (Option S thin rows / tests that #include a row source), to a fixpoint. Prints absolute paths.
import os,re,sys
W=os.environ['W']; inc=W+'/rebuild/include'; tgt=sys.argv[1]
rx=re.compile(r'^\s*#\s*include\s+"([^"]+)"',re.M)
g={}
for d,_,fs in os.walk(inc):
    for f in fs:
        p=os.path.relpath(os.path.join(d,f),inc)
        try: g[p]=set(rx.findall(open(os.path.join(d,f),errors='ignore').read()))
        except: pass
hit={tgt}; ch=True
while ch:
    ch=False
    for h,s in g.items():
        if h not in hit and s & hit: hit.add(h); ch=True
srcs={}
for root in ('rebuild/src/compiled','rebuild/tests'):
    for d,_,fs in os.walk(W+'/'+root):
        for f in fs:
            if f.endswith('.cpp'):
                p=os.path.join(d,f); srcs[p]=rx.findall(open(p,errors='ignore').read())
inset=set(p for p,s in srcs.items() if set(s)&hit)
ch=True
while ch:
    ch=False
    for p,s in srcs.items():
        if p in inset: continue
        for i in s:
            if i.endswith('.cpp'):
                q=os.path.normpath(os.path.join(os.path.dirname(p),i))
                if q in inset or any(x.endswith('/'+os.path.basename(i)) for x in inset if os.path.basename(i)==os.path.basename(x)):
                    inset.add(p); ch=True; break
print(len(hit),'headers',len(inset),'files',file=sys.stderr)
print('\n'.join(sorted(inset)))
