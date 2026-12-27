"""gendecl.py KIT CTORROW.. : AI state groups whose header declares a compiler-generated constructor (R1): header switch, Alloc row, thin constructor row -> r/KIT/{inc,e}"""
import re,sys,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; H=S+'wt_cb2_g/rebuild/include/engine/'
sys.path.insert(0,L+'r/AIS/'); import genthin as T
F=T.G.F; LA={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(L+'r/AIS/LIST_A.tsv')}
EXTRA={'CAIStateGroup_IceTrollIcicleAttack':'#define FABLE_RETAIL_ICETROLL_ICICLE_RUNNABLE_PASS32   // the tracked pointer with its real type\nclass CThing;\n'}
def members(t,cls,nl):
    """raw bytes that stand for a tracked pointer in a polymorphic class: the real type behind the same switch"""
    U='FABLE_RETAIL_'+cls.upper()+'_IMPLICIT_CTOR'
    for m in reversed(list(re.finditer(r'class %s\s*:\s*public[^;{]*\{'%cls,t))):
        e=t.index(nl+'};',m.end())+len(nl); b=t[m.start():e]; T=[]
        def f(x):
            T.append(x[5]); n=int(x[3],0)-8; old=x[0] if x[0].endswith(nl) else x[0]+nl
            return '#ifdef %s%s%sCIntelligentPointer<%s> %s;%s%s#else%s%s#endif%s'%(U,nl,x[1],x[5],x[2],nl,'%sunsigned char _pad_%s[%d];%s'%(x[1],x[2],n,nl) if n else '',nl,old,nl)
        c=re.sub(r'(?m)^([ \t]*)unsigned char\s+(\w+)\[(0x[89a-f]|8)\];([^\r\n]*?)CIntelligentPointer<([\w ]+)>[^\r\n]*\r?\n',f,b)
        if not T: continue
        names=sorted({re.sub('^const ','',x) for x in T})
        pre='#ifdef %s%s%s%s#include "engine/CIntelligentPointer.h"%s#endif%s'%(U,nl,' '.join('class %s;'%x for x in names),nl,nl,nl)
        k=t.rfind('#pragma pack(push',0,m.start()); k=k if k>=0 and '};' not in t[k:m.start()] else m.start()
        t=t[:k]+pre+t[k:m.start()]+c+t[e:]
    return t
def hdr(R,cls,addr):
    t=open(H+cls+'.h',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; U='FABLE_RETAIL_'+cls.upper()+'_IMPLICIT_CTOR'
    if U in t: return U
    n=[0]
    def f(m):
        n[0]+=1
        c='   // opt-in (account C, 2026-12-26; row 0x%s), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration'%addr.upper() if n[0]==1 else ''
        return '#ifndef %s%s%s%s#endif%s'%(U,c,nl,m[0],nl)
    t=re.sub(r'(?m)(?:^[ \t]*(?:%(c)s\(const %(c)s ?& ?\w*\)|%(c)s\(\)|(?:virtual )?~%(c)s\(\)|%(c)s ?& ?operator=\(const %(c)s ?& ?\w*\))[ \t]*;[^\r\n]*\r?\n)+'%dict(c=cls),f,t); assert n[0],cls
    t=members(t,cls,nl)
    open(R+'inc/engine/'+cls+'.h','w',newline='').write(t); return U
def clean(p):
    X=open(p).read().split('\n'); out=[]; skip=False
    for x in X:
        if re.match(r'// (Plan phase 5|Layout:|Shape:|History:|NF\d)',x): skip=True; continue
        if skip and x.startswith('//   '): continue
        skip=False; out.append(x)
    open(p,'w').write('\n'.join(out))
if __name__=='__main__':
    K=sys.argv[1]; R=L+'r/'+K+'/'; os.makedirs(R+'inc/engine',exist_ok=True); os.makedirs(R+'e',exist_ok=True)
    for a in sys.argv[2:]:
        q=LA[a]; cls,al=q[1],q[5]; U=hdr(R,cls,a)
        t=open(S+'wt_cb2_g/'+F[al]).read(); t=t.replace('#include "engine/'+cls+'.h"',EXTRA.get(cls,'')+'#include "engine/'+cls+'.h"'); m=re.search(r'(?m)^#include ',t); t=t[:m.start()]+'#define %s   // R1\n'%U+t[m.start():]
        open(R+'e/%s.cpp'%al,'w').write(t); T.thin(K,a,al); clean(R+'e/%s.cpp'%a)
