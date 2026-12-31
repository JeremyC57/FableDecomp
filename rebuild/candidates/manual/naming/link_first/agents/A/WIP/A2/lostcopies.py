"""lostcopies.py HEADOBJ NEWOBJ : every pick-any function of the two objects that is landed (Leaf line or self_symbols, one address), compared with Fable.exe at its home. Prints the ones that become right and the ones that become wrong."""
import os,sys,re,glob
sys.path.insert(0,os.environ['KEEP']); import samebytes as SB; HC=SB.HC
def allc(p):
    o=HC.Obj(p); R={}
    for nm,v,sc,ty,cl in o.sym.values():
        if sc<=0 or not nm.startswith('?') or nm in R or not o.sec[sc-1][9]&0x20 or o.sel.get(sc)!=2: continue
        A=[a for a in SB.AT.get(nm,())]
        if len(A)==1: R[nm]=(A[0],SB.check(p,A[0],nm))
    return R
def diff(a,b):
    x,y=allc(a),allc(b); return [(n,'%08x'%y[n][0]) for n in y if y[n][1]=='SAME' and x.get(n,(0,'-'))[1]!='SAME'],[(n,'%08x'%y[n][0],y[n][1]) for n in y if y[n][1]!='SAME' and (n not in x or x[n][1]=='SAME')],sum(v[1]!='SAME' for v in x.values()),sum(v[1]!='SAME' for v in y.values()),len(y)
if __name__=='__main__':
    g,l,p,q,n=diff(*sys.argv[1:3]); print('%d landed functions in the object; not as at the home: %d before, %d now; cured %d, spoiled %d'%(n,p,q,len(g),len(l)))
    for x in l: print('  SPOILED',x[1],x[0][:80],x[2][:120])
