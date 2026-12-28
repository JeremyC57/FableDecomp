"""who.py NAMEPART|ADDR ... : for an address: the row's own name and every name used for it with the rows; for a text: every address whose own or used name contains it (first 25)"""
import pickle,sys,re;P,H=pickle.load(open('/tmp/claude-0/s/912842151751/scratchpad/tmp1/na/P.pkl','rb'))
for q in sys.argv[1:]:
    if re.fullmatch('[0-9a-f]{8}',q):
        print(q,'OWN',H.get(q,'-'));[print('   used',len(c),s,' '.join(sorted(c)[:8])) for s,c in sorted(P.get(q,{}).items(),key=lambda x:-len(x[1]))]
    else:
        n=0
        for a in sorted(set(P)|set(H)):
            x={H.get(a,'')}|set(P.get(a,{}))
            m=[s for s in x if q in s]
            if m: print(a,'OWN' if H.get(a) in m else 'used',m[0]);n+=1
            if n>=25: print('...');break
