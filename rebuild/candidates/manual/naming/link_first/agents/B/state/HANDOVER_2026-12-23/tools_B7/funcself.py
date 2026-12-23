"""funcself.main(K, OUT, P): self lines of funclet rows ({funclet: (parent, symbol)}) appended to OUT/SELF_SYMBOLS.tsv, and SELF_MULTI_OK.tsv for each symbol that a funclet now shares with its parent (precedent: B_LOGICERROR_1)"""
def main(K,OUT,P):
    s=open(OUT+'/SELF_SYMBOLS.tsv').read(); have={l.split('\t')[0]:l.split('\t')[1] for l in s.splitlines()[0:] if l.count('\t')}
    open(OUT+'/SELF_SYMBOLS.tsv','a').write(''.join('%s\t%s\tRELOCATION_MATCH\tUnwind@%s\n'%(f,n,f) for f,(p,n) in sorted(P.items()) if f not in have))
    r=set()
    for f,(p,n) in P.items():
        for a in (p,f): r.add((n,a,'PLAN5 section 0.4: an unwind row is graded inside its parent object and carries the parent symbol. Parent 0x%s; the unwind rows of it in this kit share its symbol.'%p.upper()))
    open(OUT+'/SELF_MULTI_OK.tsv','w').write('symbol\taddress\treason\n'+''.join('%s\t%s\t%s\n'%x for x in sorted(r))); print('funclet self lines',len(P),'SELF_MULTI_OK',len(r))
