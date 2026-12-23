"""hand.py : hand edits of the MODES kit, on top of wip.patch (rs3_apply + dtors)"""
import subprocess,sys
def f(a): return subprocess.run('find rebuild/src/compiled -name "*_%s.cpp"'%a,shell=True,capture_output=True,text=True).stdout.strip()
def ed(a,*prs):
    p=f(a);t=open(p,newline='').read();nl='\r\n' if '\r\n' in t else '\n';t=t.replace('\r\n','\n')
    for o,n in prs:
        c=t.count(o)
        if c!=1: print(a,'count',c,o[:80]);continue
        t=t.replace(o,n)
    open(p,'w',newline='').write(t.replace('\n',nl))
D='    virtual ~CModeBase();  '; DN='    virtual ~CModeBase() { }'
ed('0073eac0',(D,DN))
MEM='''    CThing*            ParentThing;        // +4
    CAnimFilterOfGroup WeaponBasedFilter;  // +8
    long               FramesBeforeRemovingSelf;   // +0x14
    bool               Active;             // +0x18
'''
FLY=('    // slot 0: the implicit destructor, 0x00743880\n','    virtual ~CModeDragonFlying();                                                              // slot 0  0x00743880, calls 0x00743000\n')
ed('007437c0',(D,DN),('    unsigned char _body[0x18];             // ParentThing, WeaponBasedFilter, FramesBeforeRemovingSelf, Active\n',MEM),FLY)
ed('008e1150',(D,DN),('    unsigned char _body[0x18];\n',MEM),FLY)
G=('    virtual void v00();\n','''    virtual bool operator()(const CAnimationEntry &) const;                                    // slot 0  0x0073E940
    virtual CAnimFilterBase *Clone() const;                                                    // slot 1  0x0073E9A0
    virtual ~CAnimFilterOfGroup();                                                             // slot 2  0x0073E970, calls 0x00739DB0
''')
for a in ('008d9220','008d92c0'): ed(a,G)
p=f('0073eac0');t=open(p,newline='').read();nl='\r\n' if '\r\n' in t else '\n'
if 'ReferenceModeBaseDestructor' not in t: open(p,'w',newline='').write(t.rstrip()+nl+nl.join('''
namespace {
// Fidelity: scaffolding, not retail: refers to the inline destructor (retail copy 0x00739E20). With it in the object VC7.1 expands the
// members' destructors in the scalar deleting destructor 0x00739EE0 as retail does. Never called, internal to this object.
void ReferenceModeBaseDestructor(CModeBase* mode)
{
    mode->CModeBase::~CModeBase();
}
}
'''.split('\n')))
ed('008e1150',('_M_end_of_storage(alloc, 0) { }\n','_M_end_of_storage(alloc, 0) { }\n    ~CVectorBase() { if (_M_start != 0) free(_M_start); }\n'),
 ('template <class T> struct CAllocator {','extern "C" void __cdecl free(void* p);     // 0x00BFEA14\ntemplate <class T> struct CAllocator {'))
