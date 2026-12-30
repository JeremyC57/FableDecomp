"""oldnames.py KIT: every spelling the kit gives up (HAND.tsv, column old) against ALL landed sources, tests, headers and reloc_bindings.tsv at the tree's head, the kit's own rows left out.
Three looks: the exact spelling in reloc_bindings / self_symbols, the made-up class names as words, and `Class::member` calls by the member's name together with the class. A control name with a known hit must be found."""
import os,re,sys,glob
L=os.environ['L']; K=sys.argv[1]; I=f'{L}/in/{K}/'; T=L+'/tree/rebuild/'; ctl=sys.argv[2] if len(sys.argv)>2 else ''
R=set(open(I+'MODEL.tsv').read().split()[1:])|set(open(I+'rows.txt').read().split()); H=[l.rstrip('\n').split('\t') for l in open(I+'HAND.tsv')][1:]; new={q[2] for q in H}; old=sorted({(q[1],q[3]) for q in H if q[1] not in new})
cl=set(); fr=set()
for o,_ in old:
    o=re.sub(r'^__ehhandler\$','',o)
    if o.startswith('$'): continue
    m=re.match(r'\?\?(?:[0-9A-Z]|_[A-Z0-9])(\w+)@@',o) or re.match(r'\?\w+@(\w+)@@',o)
    if m: cl.add(m[1])
    m=re.match(r'\?(\w+)@@',o)
    if m: fr.add(m[1])
    cl|={x for x in re.findall(r'[UV](\w+)@@',o)}
newc=set()
for n in new: newc|=set(re.findall(r'(\w+)@@',n))
cl={c.lstrip('UV') if c.lstrip('UV') in newc else c for c in cl}-newc; print('spellings given up',len(old),'| classes',' '.join(sorted(cl)),'| free names',' '.join(sorted(fr)))
W=sorted(cl|fr|({ctl} if ctl else set())); rx=re.compile(r'\b('+'|'.join(map(re.escape,W))+r')\b'); hit={}; n=0
for top in ('src','tests','include'):
    for d,_,fs in os.walk(T+top):
        for f in fs:
            if not f.endswith(('.cpp','.h','.hpp')): continue
            n+=1; m=re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f)
            if m and m[1] in R: continue
            t=open(d+'/'+f,encoding='latin-1').read(); code=re.sub(r'//[^\n]*','',t)
            for w in set(rx.findall(t)): hit.setdefault(w,[]).append((f,'code' if re.search(r'\b'+re.escape(w)+r'\b',code) else 'comment'))
print('files read',n)
for w,v in sorted(hit.items()): print('CONTROL' if w==ctl else 'HIT',w,len(v),' '.join(f'{f}({k})' for f,k in v[:12]))
O={o for o,_ in old}; bad=0
for f in ('reloc_bindings.tsv','self_symbols.tsv'):
    for l in open(T+'oracles/'+f):
        q=l.rstrip('\n').split('\t')
        if f[0]=='r' and q[0] in O and len(q)>2 and not set(q[2].split(','))<=R: print('BINDING',q[1],q[0][:110],'witness',q[2]); bad+=1
        if f[0]=='s' and len(q)>1 and q[1] in O and q[0] not in R: print('SELF',q[0],q[1][:110]); bad+=1
print('oldnames',K,'words with hits outside the kit',len([w for w in hit if w!=ctl]),'table lines',bad)
