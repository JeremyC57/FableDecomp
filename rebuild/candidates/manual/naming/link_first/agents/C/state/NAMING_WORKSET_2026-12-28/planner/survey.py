import engine;from engine import *
if __name__=='__main__':
    H=collections.defaultdict(list)
    for l in open(ORD+'HOW.tsv',errors='surrogateescape').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3 and q[2] in('how','check','not applicable') and '/src/' in q[0]:H[q[0]].append(q)
    J={}
    for f in H:
        a=Q.fa(f);p=ORD+'ready/'+f
        if a and os.path.exists(p):J[a]=Q.rd(p).replace('\r\n','\n')
    print(len(J),'rows',flush=True);R=run(J,say='survey');pickle.dump(R,open(BD+'survey.pkl','wb'))
    print(collections.Counter(r['own'] if isinstance(r,dict) else r[:30] for r in R.values()))
