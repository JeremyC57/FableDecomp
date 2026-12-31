"""selcmp.py STAGE ROWSFILE SYMBOL=HOME.. : copies of SYMBOL in HEAD's objects (w/ref/hd/obj) of ROWSFILE against the home object of the stage (w/STAGE/on/obj): selection, size, equal bytes and targets, functions that refer to it"""
import sys,os; sys.path.insert(0,os.environ['S']+'/keep/ED6'); import fcmp
st,rf=sys.argv[1:3]; R=open(rf).read().split()
for x in sys.argv[3:]:
    s,h=x.rsplit('=',1); H=fcmp.f('w/%s/on/obj/%s.obj'%(st,h)); H=H.get(s) or max(H.values(),key=lambda v:v[1]); print(s[:70],'home',h,H[:2])
    for a in R:
        p='w/ref/hd/obj/%s.obj'%a
        if not os.path.exists(p): continue
        d=fcmp.f(p)
        if s in d: print('  ',a,d[s][:2],'same' if d[s][2:]==H[2:] else 'DIFFERENT','referred to by',[k[:40] for k,v in d.items() if any(z==s for _,z in v[3])])
