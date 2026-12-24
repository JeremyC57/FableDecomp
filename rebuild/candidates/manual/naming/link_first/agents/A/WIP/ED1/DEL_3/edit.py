"""edit.py ROOT : DEL_3: constructor rows in RS2's text (retail's virtual functions declared) with the out-of-line destructor declared, and the class's deleting destructor as a thin row of them.
pairs.txt = row name unit dtor_home mode (call: `virtual ~X();` declared; implicit: left to the compiler)"""
import os,re,subprocess,sys
K=os.environ['KEEP']+'/DEL_3/'; S=os.environ['S']; root=sys.argv[1]; F={x.rsplit('_',1)[1][:8]:x for x in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if x.endswith('.cpp')}
rd=lambda p:open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
def wr(f,t): open(root+'/'+f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
R=[]; FIX=__import__('importlib').import_module('fix') if os.path.exists(K+'fix.py') and not sys.path.insert(0,K) else None
IMP=__import__('importlib').import_module('imp_forms') if os.path.exists(K+'imp_forms.py') else None
for l in open(K+'pairs.txt'):
    if l.startswith('#') or not l.strip(): continue
    a,s,p,d,mode=l.split()[:5]; m=re.fullmatch(r'\?\?_G([\w@]+?)@@UAEPAXI@Z',s); cls=m[1].split('@')[0]; full='::'.join(reversed(m[1].split('@')))
    f=F[p]; h=rd(f); t=rd(S+'/research/RS2/rows/%s.cpp'%p) if os.path.exists(S+'/research/RS2/rows/%s.cpp'%p) else h; n='\r\n' if '\r\n' in h else '\n'; t=t.replace('\r\n','\n')
    if subprocess.run(['git','diff','--quiet','ef54e71a97','HEAD','--',f]).returncode: print('CHANGED since the snapshot',p); continue
    if mode=='call' and not re.search(r'virtual ~%s\(\)'%cls,t):
        c=re.search(r'(?m)^(?:class|struct)\b[^;{]*\b%s\b[^;{]*\{'%cls,t) or re.search(r'(?m)^\s*(?:class|struct)\b[^;{]*\b%s\b[^;{]*\{'%cls,t); assert c,(p,cls); i=c.end(); j=re.compile(r'(?m)^[ \t]*virtual ').search(t,i); assert j,(p,'no virtual')
        t=t[:j.start()]+'    virtual ~%s();%s// 0x%s: retail calls it\n'%(cls,' '*max(1,40-len(cls)),d.upper())+t[j.start():]
    if IMP and mode=='implicit' and IMP.imp(p,t): t=IMP.imp(p,t)
    if FIX: t=FIX.fix(p,t)
    wr(f,t.replace('\n',n)); R.append(p)
    f=F[a]; n='\r\n' if '\r\n' in rd(f) else '\n'
    wr(f,("// %s::`scalar deleting destructor'(unsigned int) -- the compiler's own function of the class: it runs the destructor and frees the object when bit 0 of the flags is set\n// Leaf: %s\n// Unit: Option S thin row (owner ruling 2026-11-24) of 0x%s, whose file writes the class table and with it this function; it has no code of its own.\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s; the callees are named by the unit.\n#include \"../%s\"\n"%(full,s,p.upper(),a.upper(),F[p][len('rebuild/'):])).replace('\n',n)); R.append(a)
HN={x[:8]:None for x in sorted(os.listdir(K+'homes')) if x.endswith('.cpp')}
for d in HN:   # the destructor homes with an address-made class
    f=F[d]; h=rd(f); n='\r\n' if '\r\n' in h else '\n'; h=h.replace('\r\n','\n'); c=open(K+'homes/%s.cpp'%d).read(); cls=re.search(r'object->(\w+)::~',c)[1]; full=cls; s='??1%s@@UAE@XZ'%cls
    top=[]
    for x in h.split('\n'):
        if not x.startswith('//') and x.strip(): break
        top.append(x)
    r=re.search(r'(?m)^// Retail[ :].*$',h)
    wr(f,('// %s::~%s() -- the destructor the compiler makes: the members with a destructor in reverse order, then the base class by tail jump\n// Leaf: %s\n%s\n// Name and members: the deleting destructor 0x%s of the class (slot 0 of its table) calls it; members and offsets of Ego_r.pdb. Before: an aggregate named by its address.\n// Shape: no table store, so the class declares no destructor here (as 0x0078AFC0).\n'%(full,cls,s,r[0] if r else '// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s'%d.upper(),{q.split()[3]:q.split()[0].upper() for q in open(K+'pairs.txt') if q.strip() and q[0]!='#'}[d])+c).replace('\n',n)); R.append(d)
open(K+'rows.txt','w').write('\n'.join(R)+'\n'); print(len(R),'rows')
