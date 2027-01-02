"""every function of the kit's objects (builder) against the head's: state against the home, and who uses a function that differs or has no home and is new"""
import sys,os; sys.path.insert(0,os.environ['KEEP']+'/used'); from show import *; from scan import compare,LEAF
O=S+'/codex_review/kits/%s/_work/obj/'%os.environ['KIT']; O=O if os.path.isdir(O) else S+'/lanes/ED2/work_%s/obj/'%os.environ['KIT']   # the newest build first
def st(o,n):
    if n not in o.fn: return '-'
    H=sorted(T.get(n,())); R=[compare(o,n,h) for h in H]
    return 'no home' if not R else 'equal' if any(x[0]=='equal' for x in R) else R[0][0]+' '+R[0][1][:100]
for a in open('w/'+os.environ['KIT']+'/rows').read().split():
    o,q=Ob(O+a+'.head.obj'),Ob(O+a+'.new.obj'); U={}; own=LEAF[a]; own=own if own in q.fn else next(x for x in q.fn if x.startswith((own,'?'+own+'@','@'+own+'@')))
    for f in q.fn:
        for _,(x,w,s2,c),t in q.code(f)[1]: U.setdefault(x,set()).add(f)
    live={own}; todo=[own]
    while todo:
        f=todo.pop()
        for _,(x,w,s2,c),t in (q.code(f)[1] if f in q.fn else ()):
            if x in q.fn and x not in live: live.add(x); todo.append(x)
    print('==',a,own,'|',st(o,own),'->',st(q,own))
    for n in sorted(set(o.fn)|set(q.fn)):
        x,y=st(o,n),st(q,n)
        if x!=y or y not in('equal','no home','-'): print('  ',n[:150],'|',x,'->',y,'|','gone' if y=='-' else 'used' if n in live else 'not reached from the row')
