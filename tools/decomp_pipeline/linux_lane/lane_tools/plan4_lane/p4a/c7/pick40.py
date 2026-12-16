# pick40.py PROOF OUT : the C7A table: tier A first, then B; one row per address (its best hint); header declaration status; files to touch
import re, os, sys
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_p4a10'
L=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])][1:]
rank={'A':0,'A!':1,'B':2,'B!':3}
best={}
for q in L:
    if q[2] not in rank: continue
    if q[0] not in best or rank[q[2]]<rank[best[q[0]][2]]: best[q[0]]=q
def hdr(h):
    m=re.match(r'^\?\?([01])(\w+)@',h); m2=re.match(r'^\?(\w+)@(\w+)@',h)
    if m: meth,cls=m.group(2) if m.group(1)=='0' else '~'+m.group(2),m.group(2)
    elif m2: meth,cls=m2.group(1),m2.group(2)
    else: return 'n/a'
    p=W+'/rebuild/include/engine/%s.h'%cls
    if not os.path.exists(p): return 'no header'
    t=open(p,errors='replace').read()
    d=[x.strip()[:100] for x in t.splitlines() if re.search(r'(^|[\s*&~])%s\s*\('%re.escape(meth),x)]
    return ('decl: '+' | '.join(d))[:200] if d else 'header, no decl'
rows=sorted(best.values(), key=lambda q:(rank[q[2]],q[0]))[:40]
with open(sys.argv[2],'w') as o:
    o.write('address\ttier\thint (PDB spelling)\tpdb_sets\tegor_order\tfablewin_order\trtti\tconflicts\tegor_anchors\tfablewin_anchors\theader\tfiles_to_touch\tspellings\n')
    for q in rows:
        sp=re.findall(r'(\S+)\[([^\]]*)\]',q[11]); n=set()
        for s,b in sp:
            if s!=q[3]:
                for x in b.split(','):
                    if x: n.add('self' if x=='self' else x)
        o.write('\t'.join([q[0],q[2],q[3],q[4],q[5],q[6],q[7],q[8],q[9],q[10],hdr(q[3]),str(len(n)),q[11]])+'\n')
print(len(rows))
