# screen0.py UNTRIED.tsv : per E3 address: current self, RTTI class, vftable slots holding it, PDB candidates (method name on that class), header
import sys,os,re,glob,collections
W=os.environ['W']
nw={}
for l in open(W+'/rebuild/candidates/manual/pending/2026-12-15_naming_census/NAMING_WORK.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); nw.setdefault(q[0],[]).append(q)
rt=collections.defaultdict(list)
for l in open(W+'/rebuild/manifest/rtti-vtables-full.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3: rt[q[3]].append((q[0],q[1],q[2]))
pdb=collections.defaultdict(set)
for k,f,c in (('R','egor_pdb_names.tsv',1),('F','fablewin_pdb_names.tsv',1),('D','egod_carved_names.tsv',0)):
    for l in open(W+'/ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>c:
            s=q[c]; m=re.match(r'^\?([^?@$][^@]*)@([^@]+)@',s)
            if m: pdb[(m.group(1),m.group(2))].add((k,s))
hdr=set(os.path.basename(p)[:-2] for p in glob.glob(W+'/rebuild/include/engine/*.h'))
for l in open(sys.argv[1]):
    q=l.rstrip('\n').split('\t'); a,cls=q[0],q[4]
    sp=[x[3] for x in nw.get(a,[])]
    m=None
    for s in sp:
        mm=re.match(r'^\?([^?@$][^@]*)@',s)
        if mm: m=mm.group(1)
        mm=re.match(r'^_?'+re.escape(cls)+r'_([A-Za-z0-9]+)',s.lstrip('?'))
        if mm: m=mm.group(1)
    slots=';'.join('%s@%s:%s'%(c,v,k) for c,v,k in rt.get(a,[]))[:120]
    cand=sorted(pdb.get((m,cls),set())) if m else []
    hs=[h for h in hdr if h==cls or h.endswith('_'+cls)]
    names=sorted(set(s for k,s in cand))
    print('\t'.join([a,cls,'|'.join(sp)[:110],str(m),slots,'H:'+','.join(hs),'P%d:'%len(names)+' '.join(names)[:300], ''.join(sorted(set(k for k,s in cand)))]))
