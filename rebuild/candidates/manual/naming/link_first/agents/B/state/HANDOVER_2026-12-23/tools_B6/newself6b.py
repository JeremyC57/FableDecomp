"""newself6b.py kNN : homes gate step 6b treats as new selves (no line or another symbol in self_symbols.tsv) that kNN/lists.out reports with a differing copy outside the kit"""
import sys,re
P='LANEROOT/p9_b6/'; NA=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
S={l.split('\t')[0]:l.split('\t')[1] for l in open(P+'wt2/rebuild/oracles/self_symbols.tsv') if '\t' in l}
for k in sys.argv[1:]:
    H={q[0]:q[2] for q in (l.split('\t') for l in open(P+k+'/HAND.tsv').read().split('\n')[1:] if l) if q[0]==q[3]}
    new={a for a,s in H.items() if NA(S.get(a,''))!=NA(s)}; n=0
    for l in open(P+k+'/lists.out'):
        m=re.match(r'DIFF kit (\w+)',l)
        if m and m[1] in new: n+=1; print(k,'NEW SELF' ,'(no line)' if m[1] not in S else '',l.strip()[:300])
    print(k,len(new),'new selves',n,'with a differing outside copy')
