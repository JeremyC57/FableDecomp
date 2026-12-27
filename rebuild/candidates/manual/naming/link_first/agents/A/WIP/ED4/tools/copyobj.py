"""copyobj.py KEEPFOLDER OBJDIR : copyck over the trial objects (OBJDIR/ADDR.new.obj): copies of other homes that differ from Fable.exe there; USED = referenced from another function; NEW = HEAD's object has not the same copy"""
import os,sys,re,glob
sys.path.insert(0,os.environ['L']+'/tools'); import copyck as c
F=sys.argv[1]; O=sys.argv[2]; n=0
for a in open(F+'/rows.txt').read().split():
    p='%s/%s.new.obj'%(O,a); h='%s/%s.head.obj'%(O,a)
    if not os.path.exists(p): print(a,'no object'); continue
    H=c.funcs(h) if os.path.exists(h) else {}; N=c.funcs(p)
    for q in c.check('/nonexistent',p,None):
        if q[0]==a: continue
        n+=1; print(a,'copy of',q[0],q[1][:100],q[2],'USED' if q[3] else 'unused','same as HEAD' if H.get(q[1])==N[q[1]] else 'NEW')
print(n,'differing copies')
