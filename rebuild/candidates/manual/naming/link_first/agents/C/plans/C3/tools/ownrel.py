"""ownrel.py: independent check of every PROVEN row: each name the own function (retail-equal) refers to in the NEW object against FIN at retail's target: ok / WRONG (a landed address under another name). -> tmp/ownrel.tsv"""
import sys,os; H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H]
from work import *
def rel(o,va):
    r=[]
    for n,f in funcs(o).items():
        d,tg=vs_retail(f,va,X_)[:2]
        if not d and len(f[0])>4: r.append((n,tg))
    return r
if __name__=='__main__':
    hf={r[0] for r in RD('hdrfix.tsv') if r[1]=='PROVEN'} if os.path.exists(T+'/tmp/hdrfix.tsv') else set(); th={r[0] for r in RD('thin.tsv') if r[1]=='PROVEN'}
    rows=[r[0] for r in RD('final.tsv') if r[1]=='PROVEN'] if len(sys.argv)<2 else sys.argv[1:]; out=[]
    PU=set(); 
    for a in rows:
        o1=T+('/tmp/fin/thin_%s.obj' if a in th else '/tmp/fin2/%s.obj' if a in hf else '/tmp/fin/%s.obj')%a; va=int(a,16)
        o=head(a)[0]; L=rel(o1,va); L0=rel(o,va)
        if not L: out.append((a,'no own function','')); continue
        n,tg=max(L,key=lambda z:(z[0]==FIN.get(a),len(z[1]))); n0,tg0=max(L0,key=lambda z:len(z[1])) if L0 else ('',{})
        bad=lambda t: {s:'%08x'%min(v) for s,v in t.items() if FIN.get('%08x'%min(v)) not in(None,s)}
        b1,b0=bad(tg),bad(tg0); X={x for q,_,_,x,_ in [r for r in RD('edits.tsv')[1:] if r[0]==a]}
        out.append((a,'WRONG' if b1 else 'ok','; '.join('%s at %s should be %s%s'%(s[:60],h,FIN[h][:60],' (before: the same)' if s in b0 else '') for s,h in b1.items())))
    open(T+'/tmp/ownrel.tsv','w').writelines('\t'.join(z)+'\n' for z in out)
    import collections; print(collections.Counter(z[1] for z in out))
