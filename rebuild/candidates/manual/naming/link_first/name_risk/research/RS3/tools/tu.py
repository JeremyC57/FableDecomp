"""tu.py <name> : writes a test TU with the full chains of the classes on stdin (one per line); every class gets a constructor so that VC7.1 writes its table."""
from block import *
def tu(classes,mut=None):
    order=[];slots={}
    for c in classes:
        ch=chain_of(c)
        for x in ch[::-1]:
            if x not in slots:
                sl=slots_for(x,c)
                if sl is None: raise SystemExit('no slots '+x+' for '+c)
                slots[x]=sl; order.append(x)
    # bases first
    used=set();body={};prob=[]
    for x in order:
        b=chain_of(x)[1:2]; nb=len(slots[b[0]]) if b else 0
        sl=slots[x]
        # a slot that retail fills with another function than the base although the PDB has no override
        L_,u,p=decls(x,sl,nb); body[x]=(b,L_); used|=u; prob+=[(x,q) for q in p]
    fw,nest,p2=forwards({(k,n) for k,n in used if n not in body or not any('::'.join(n.split('::')[:i]) in F for F in FULL for i in range(1,len(n.split('::'))))}); prob+=[('types',q) for q in p2]
    names=set(order)
    out=['// generated test unit: virtual functions only']+fw
    for o in sorted(set(nest)):
        if o not in names and not any(x.startswith(o+'::') for x in names): 
            q=o.split('::'); s='class %s { public: %s };'%(q[-1],' '.join(sorted(nest[o])))
            for ns in q[:-1][::-1]: s='namespace %s { %s }'%(ns,s)
            out.append(s)
    outer={}
    for x in order:
        b,L_=body[x]; q=x.split('::'); nm=q[-1]
        d='class %s%s { public:\n%s%s\npublic: %s();\n};'%(nm,' : public '+b[0] if b else '',('    '+' '.join(sorted(nest[x]))+'\n') if x in nest else '','\n'.join(L_),nm)
        k=next((i for i in range(1,len(q)) if any('::'.join(q[:i]) in F for F in FULL)),None)
        if k is not None:                                   # nested in a class: all nested ones of that class together, in chain order
            o='::'.join(q[:k])
            if o in outer: out[outer[o]]=out[outer[o]].replace('/*more*/',d+'\n/*more*/'); continue
            d='class %s { public:\n%s\n%s\n/*more*/\n};'%(q[k-1],' '.join(sorted(nest.get(o,()))),d); q=q[:k]
        for ns in reversed(q[:-1]): d='namespace %s {\n%s\n}'%(ns,d)
        out.append(d)
        if k is not None: outer['::'.join(q)]=len(out)-1
    for x in order: out.append('%s::%s() { }'%(x,x.split('::')[-1]))
    return '\n'.join(out)+'\n',slots,prob
if __name__=='__main__':
    cl=[l.strip() for l in sys.stdin if l.strip()]; t,sl,prob=tu(cl); os.makedirs(ME+'work',exist_ok=True); open(ME+'work/'+sys.argv[1]+'.cpp','w').write(t); pickle.dump({c:[x['name'] for x in s] for c,s in sl.items()},open(ME+'work/'+sys.argv[1]+'.exp','wb'))
    print(len(cl),'classes',len(sl),'with bases; problems',len(prob),prob[:10])
