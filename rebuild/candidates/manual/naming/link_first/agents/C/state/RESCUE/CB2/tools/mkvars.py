"""mkvars.py ROW SPEC.py : SPEC defines V={'name':[(old,new),..]}; writes r/C_VAR_name/e/ROW.cpp from r/'+(sys.argv[3] if len(sys.argv)>3 else "C_AISTATE_6")+'/e/ROW.cpp"""
import sys,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'; a=sys.argv[1]; g={}; exec(open(sys.argv[2]).read(),g)
for v,ed in g['V'].items():
    t=open(L+''+(sys.argv[3] if len(sys.argv)>3 else "C_AISTATE_6")+'/e/%s.cpp'%a).read()
    for o,n in ed: assert t.count(o)>=1,(v,o[:60]); t=t.replace(o,n)
    d=L+'C_VAR_'+v; os.makedirs(d+'/e',exist_ok=True)
    if not os.path.lexists(d+'/inc'): os.symlink(L+''+(sys.argv[3] if len(sys.argv)>3 else "C_AISTATE_6")+'/inc',d+'/inc')
    open(d+'/e/%s.cpp'%a,'w').write(t)
print(' '.join(g['V']))
