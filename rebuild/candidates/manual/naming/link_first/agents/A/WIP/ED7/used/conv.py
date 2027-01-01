"""conv.py NEWOBJDIR OLDOBJDIR ROW.. : free functions (YA cdecl / YI fastcall) of the new and the old object: reached from the own function or not, address, equal to Fable.exe there"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
cv=lambda f:(re.search(r'@@(Y[AIG])',f) or [0,''])[1]
def side(p,a):
    n=Ob('%s/%s.obj'%(p,a)); own=LEAF.get(a); own=own if own in n.fn else next((x for x in n.fn if len(n.code(x)[0])>=5 and compare(n,x,a)[0]=='equal'),None); R=n.reach(own) if own else {}; d={}
    for f,(sc,v,c) in n.fn.items():
        if cv(f): hs=sorted(T.get(f,())); d[f]=('called' if sc in R else 'not called', cv(f), hs[0] if hs else '-', ('equal' if any(compare(n,f,h)[0]=='equal' for h in hs) else 'differs') if hs else '')
    for k,s in n.sec.items():
        if k in R or 1:
            for _,i,_t in s[2]:
                f=ah(n.sy[i][0])
                if n.sy[i][2]==0 and cv(f): d[f]=('called' if k in R else 'not called',cv(f),(sorted(T.get(f,())) or ['-'])[0],'outside')
    return own,d
for a in A[2:]:
    (o1,x),(o2,y)=side(A[0],a),side(A[1],a); print('##',a,'own equal' if o1 else 'OWN NOT EQUAL')
    key=lambda f:f.replace('@@YA','@@Y?',1).replace('@@YI','@@Y?',1); m={key(f):v for f,v in y.items()}; 
    for f,v in sorted(x.items(),key=lambda q:(q[1][0],q[0])):
        o=m.get(key(f)); 
        if v[0]=='called' or o and o[1]!=v[1]: print('  ',v[0],v[1],v[2],v[3],'| before',(o[1]+' '+o[0]+' '+o[2]) if o else 'absent','|',f[:110])
