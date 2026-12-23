"""names.py : second step of the MODES kit: constructor of CModeBase by its PDB name in all callers, the two slot functions, CModeKnockedDown"""
import subprocess,re
def f(a): return subprocess.run('find rebuild/src/compiled -name "*_%s.cpp"'%a,shell=True,capture_output=True,text=True).stdout.strip()
def rd(a): return open(f(a),newline='').read()
def wr(a,t): open(f(a),'w',newline='').write(t)
def ed(a,*prs):
    t=rd(a)
    for o,n in prs:
        if t.count(o)!=1: print(a,'count',t.count(o),o[:80]);continue
        t=t.replace(o,n)
    wr(a,t)
R='0073eac0 00740820 00861e00 0073fdb0 008d7de0 008d9220 008d92c0 008d7cd0 00741fe0 007437c0 007438a0'.split()
for a in R:
    t=rd(a)
    t=re.sub(r'(?m)^(\s+)CModeBase\(CThing\* (thing|parent)\);',r'\1CModeBase(CThing& \2);',t)
    t=t.replace(': CModeBase(&thing)',': CModeBase(thing)').replace(': CModeBase(&parent)',': CModeBase(parent)')
    t=t.replace('CModeDragonFlyingBase(CThing* thing)','CModeDragonFlyingBase(CThing& thing)').replace(': CModeDragonFlyingBase(&thing)',': CModeDragonFlyingBase(thing)')
    t=re.sub(r'CModeBase::CModeBase\(CThing\*\)','CModeBase::CModeBase(CThing&)',t)
    wr(a,t)
ed('0073eac0',('CModeBase::CModeBase(CThing* thing)','CModeBase::CModeBase(CThing& thing)'),(': ParentThing(thing)',': ParentThing(&thing)'))
ed('00740820',('    CModeKnockedDown(CThing* thing);','    CModeKnockedDown(CThing& thing);'),('CModeKnockedDown::CModeKnockedDown(CThing* thing)\n','CModeKnockedDown::CModeKnockedDown(CThing& thing)\n'))
