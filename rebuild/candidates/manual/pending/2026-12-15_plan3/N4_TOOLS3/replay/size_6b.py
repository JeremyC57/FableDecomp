# text-only sizing: per landed/pending plan3 kit, the new selves (SELF_SYMBOLS.tsv lines of kit rows) and the landed objects that the shared
# orphan cache (newest entry per row) lists as defining them, minus the candidates 6b reads today (census callers of the address,
# reloc_bindings rows there, the kit's rows and their Option S parents/unit). Approximate: today's cache, not the tree each kit gated on.
import os, re, collections, sys
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; R='/home/user/FableDecomp'
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
newest={}
for f in os.listdir(S+'/orphan_cache'):
    a=f.split('.')[0]; m=os.path.getmtime(S+'/orphan_cache/'+f)
    if a not in newest or m>newest[a][0]: newest[a]=(m,f)
D=collections.defaultdict(set)
for a,(m,f) in newest.items():
    for l in open(S+'/orphan_cache/'+f,errors='replace'):
        if l.startswith('D\t'): D[NA(l[2:].strip())].add(a)
callers=collections.defaultdict(set); cached=set()
for f in os.listdir(S+'/census/cache'):
    a=f.split('.')[0].lower(); cached.add(a)
    for l in open(S+'/census/cache/'+f,errors='replace').read().splitlines()[1:]:
        q=l.split('\t')
        if len(q)>1: callers[q[1].lower()].add(a)
for l in open(R+'/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>2: callers[q[1].lower()].add(q[2].lower())
K=S+'/tools2/kits'; tot=0; kits=0; out=[]
for k in sorted(os.listdir(K)):
    p=K+'/'+k+'/SELF_SYMBOLS.tsv'
    if not os.path.isfile(p): continue
    rows={l.split('\t')[0].lower() for l in open(K+'/'+k+'/rows.txt').read().split('\n') if l.strip()} if os.path.isfile(K+'/'+k+'/rows.txt') else set()
    rows|={l.split('\t')[0].lower() for l in open(K+'/'+k+'/OWNERS.tsv').read().splitlines()[1:] if l.strip()} if os.path.isfile(K+'/'+k+'/OWNERS.tsv') else set()
    par={}
    if os.path.isfile(K+'/'+k+'/OPTION_S.tsv'):
        for l in open(K+'/'+k+'/OPTION_S.tsv').read().splitlines()[1:]:
            q=l.split('\t')
            if len(q)>1: par[q[0].lower()]=q[1].lower()
    g=0; det=[]
    for l in open(p,errors='replace').read().splitlines():
        q=l.split('\t')
        if len(q)<2 or not re.fullmatch(r'[0-9a-fA-F]{8}',q[0]) or not q[1]: continue
        a=q[0].lower(); s=NA(q[1])
        if a not in rows: continue
        unit={a,par.get(a,'')}|{t for t,pp in par.items() if pp in (a,par.get(a))}
        known=callers.get(a,set())|rows|unit
        gain=sorted(D.get(s,set())-known)
        if gain: g+=len(gain); det.append('%s %s +%d (%s)'%(a,s[:70],len(gain),' '.join(gain[:8])))
    if g: kits+=1; tot+=g; out.append('%s\t%d\t%s'%(k,g,'; '.join(det[:6])))
print('kits whose 6b would gain definer candidates:',kits,'| candidate objects gained:',tot)
print('\n'.join(out))
