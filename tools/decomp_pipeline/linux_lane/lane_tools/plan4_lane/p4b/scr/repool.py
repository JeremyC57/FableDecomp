import json, collections, re
N="/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_p4b/rebuild/candidates/manual/pending/2026-12-15_naming_census/NAMING_WORK.tsv"
A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
nw=collections.defaultdict(list)
for l in open(N,errors='replace').read().splitlines()[1:]:
    q=l.split('\t'); nw[q[0]].append(q)
isdata=lambda s: not s.startswith('??') and re.search(r'@@[0-3]',s) is not None
rows=[l.rstrip('\n').split('\t') for l in open('screen/SCREEN.tsv').read().splitlines()[1:]]
out=open('REPOOL.tsv','w'); out.write('thunk\tinit\tverdict\tclass\taligned16\tdatum\tdatum_symbol\tsym_class\tother_spellings(binders excl thunk)\tdtor\n')
c=collections.Counter(); al=collections.Counter()
for d0,ini,thk,v,cause,det in rows:
    a16='y' if int(thk,16)%16==0 else 'n'
    if v!='EQ': c['NEQ']+=1; out.write('\t'.join([thk,ini,v,'NEQ:'+cause,a16,'-','-','-','-','-'])+'\n'); continue
    det=json.loads(det); rl=[x.split('->') for x in det.get('relocs',[])]
    dl=[(s,r.split(':')[0]) for s,r in rl if isdata(s)]
    fl=[s for s,r in rl if not isdata(s)]
    if not dl: c['P6_no_data_reloc']+=1; out.write('\t'.join([thk,ini,v,'P6_no_data_reloc',a16,'-',' '.join(s for s,r in rl),'-','-','-'])+'\n'); continue
    sym,da=dl[0]; dt=fl[-1] if fl else '-'
    sps=nw.get(da,[])
    me=[q for q in sps if A(q[3])==A(sym)]; cls=me[0][4] if me else 'not_in_census'
    oth=[]
    for q in sps:
        if A(q[3])==A(sym): continue
        bs=[b for b in q[8].split(',') if b and b!=thk and b!='self']
        if bs: oth.append(f"{q[3]}[{q[4]}]:{','.join(bs)}")
    if cls.startswith('pdb') and not oth: k='P1_closes'
    elif cls.startswith('pdb'): k='P2_other_binders'
    else: k='P3_init_symbol_'+cls.split(':')[0]
    c[k]+=1; al[(k,a16)]+=1
    out.write('\t'.join([thk,ini,v,k,a16,da,sym,cls,' | '.join(oth) or '-',dt])+'\n')
print(c); print(sorted(al.items()))
