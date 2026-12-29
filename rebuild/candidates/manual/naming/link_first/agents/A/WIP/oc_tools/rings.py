import sys,os,collections
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); import order_link as K
S=os.environ['S']; rd=K.rd; objs=[l[0] for l in rd('.txt')]; F=rd('_first.tsv')[1:]; st=[l[0] for l in rd('_startup.txt')]; rg={tuple(l[:2]) for l in rd('_rings.tsv')[1:]}
new=[l.split('\t') for l in open(S+'/oc/lof_new.tsv').read().splitlines()[-509:]]; NW={tuple(x[:2]) for x in new}
pairs={(x[0],x[1]) for x in F}-rg; starts=set(zip([a for a in st if a in set(objs)],[a for a in st if a in set(objs)][1:])); have=set(objs); out=[]
while True:
    E=collections.defaultdict(set)
    for a,b in pairs|starts:
        if a in have and b in have: E[a].add(b)
    o=K.order(objs,E); rest=have-set(o)
    if not rest: break
    r=K.ring(rest,E); es=list(zip(r,r[1:])); cand=[e for e in es if e in NW and e in pairs] or [e for e in es if e in pairs]
    pairs.discard(cand[0]); out.append((r,cand[0]))
for r,e in out:
    print(' -> '.join(r),'| left out',e, '| start-up' if any(x in starts for x in zip(r,r[1:])) else '')
    for x in F+new[:0]:
        if (x[0],x[1]) in set(zip(r,r[1:])): print('     ',x[0],x[1],x[2][:110],x[3],x[4])
print(len(out))
