"""cmp2.py OBJ HOME [all] : the copy bound to HOME in OBJ beside Fable.exe (difference lines; all = every line)"""
import sys,os,re,difflib; AA=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from show import *; A=AA
o=Ob(A[0]); h=A[1]
for n in [f for f in o.fn if h in T.get(f,())]:
    x,y=side_exe(int(h,16)),side_obj(o,n); print('##',h,n[:150]); k=lambda q:[(m+' '+(re.sub(r'\+[0-9a-f]+$','+',t) if m[0]=='j' else t)) for _,m,t in q]
    for tg,a,b,c,d in difflib.SequenceMatcher(None,k(x),k(y),autojunk=False).get_opcodes():
        if tg=='equal' and 'all' not in A: print('   = %d lines'%(b-a)); continue
        for i in range(max(b-a,d-c)): print(' %s %-62s| %s'%(' ' if tg=='equal' else '*',('%x %s %s'%x[a+i])[:62] if a+i<b else '',('%x %s %s'%y[c+i])[:80] if c+i<d else ''))
