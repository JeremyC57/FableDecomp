"""edit.py : (tree root) the source edits of NE3_MORPHABLE_1"""
import glob,os,re,sys
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import headers,tests
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def inc(a): return '#include "../%s"\n'%row(a)[len('rebuild/'):]
K='kit NE3_MORPHABLE_1'
LOCAL={'CMember_00c185b0':'00c0a5c0 00c0fdf0 00c0fe90 00c0fee0 00c30400 00c30450 00c304a0'.split(),
 'CMember_00c17b10':'00c09b70 00c09f30 00c0f580 00c0f780 00c0fe40 00c10320 00c302b0 00c30300 00c30350 00c30550 00c30640 00c30730'.split(),
 'CListImpl':['00c0a610','00c10400','00c104f0'],'CNode_00c0a6d0':['00c0a6d0'],'CSmallNode_00c0edf0':['00c0edf0'],'CSmallNode_00c0ece0':['00c0ece0'],'CNode':['00c304f0','00c305e0','00c306d0']}
CALLERS=sorted(a for v in LOCAL.values() for a in v)
CTOR=set('00c0a5c0 00c0a610 00c0a6d0 00c0edf0 00c0fdf0 00c0fe90 00c0fee0 00c10400 00c104f0 00c30400 00c30450 00c304a0 00c304f0 00c305e0 00c306d0'.split())
OWNBASE=('00c09b70','00c0a610','00c10400','00c104f0')      # these model CTypedListBase themselves
LEAF={l.split()[0]:l.split()[1] for l in '''00c09f30 ??1CVtable_012b1c40@@QAE@XZ
00c0a5c0 ??0CVtable_012b1c40@@QAE@PAX@Z
00c0edf0 ??0CCombatAbilityStrafeDef_00c0edf0@@QAE@PAUCOwner_00c0edf0@@@Z
00c0f580 ??1CVtable_012b2350@@QAE@XZ
00c0f780 ??1CVtable_012b23a0@@QAE@XZ
00c0fdf0 ??0CVtable_012b2560@@QAE@PAX@Z
00c0fe40 ??1CVtable_012b2560@@QAE@XZ
00c0fe90 ??0CVtable_012b2350@@QAE@PAX@Z
00c0fee0 ??0CVtable_012b23a0@@QAE@PAX@Z
00c10320 ??1CNavButton_00c10320@@UAE@XZ
00c302b0 ??1CVtable_012b4b48@@QAE@XZ
00c30300 ??1CVtable_012b4b90@@QAE@XZ
00c30350 ??1CVtable_012b4bd8@@QAE@XZ
00c30400 ??0CVtable_012b4b48@@QAE@PAX@Z
00c30450 ??0CVtable_012b4b90@@QAE@PAX@Z
00c304a0 ??0CVtable_012b4bd8@@QAE@PAX@Z
00c304f0 ??0CTypedContainer_00c304f0@@QAE@XZ
00c30550 ??1CTypedContainer_00c30550@@QAE@XZ
00c305e0 ??0CTypedContainer_00c305e0@@QAE@XZ
00c30640 ??1CTypedContainer_00c30640@@QAE@XZ
00c306d0 ??0CTypedContainer_00c306d0@@QAE@XZ
00c30730 ??1CTypedContainer_00c30730@@QAE@XZ'''.splitlines()}
def caller(a,loc):
    p=row(a); t=open(p,newline='').read(); assert '\r' not in t,a
    t,n=re.subn(r'^struct %s \{(?:[^\n]*\};[^\n]*\n|.*?^\};[^\n]*\n)\n?'%loc,'',t,count=1,flags=re.S|re.M); assert n==1,(a,loc)
    m=re.search(r'^// Vendor naming V2 [^\n]*0x00C17B10[^\n]*\n',t,re.M)
    if m:       # the part about 0x00C17B10 goes, the other addresses of the line stay
        h,q=m[0].rstrip('\n').split('): ',1); q=[x for x in q.split('; ') if not x.startswith('0x00C17B10')]
        t=t.replace(m[0],h+'): '+'; '.join(q)+'\n' if q else '')
    t=re.sub(r'\b%s\b'%loc,'PKCTRMorphable',t)
    L=t.split('\n'); k=next(i for i,l in enumerate(L) if l and not l.startswith('//')); cm=L[:k]
    while cm and not cm[-1]: cm.pop()
    if a in LEAF:
        assert not any(l.startswith('// Leaf:') for l in cm),a; cm.insert(1,'// Leaf: '+LEAF[a])
    if a=='00c0edf0': does='The three small list members are'
    elif a in('00c0ece0','00c0a6d0','00c104f0','00c10320'): does='The list members are'
    else: does='The member at +8 is'
    what=' and '.join(x for x,c in(('constructor 0x00C185B0',a in CTOR),('destructor 0x00C17B10',a not in CTOR or a in('00c10400','00c104f0'))) if c)
    cm.append('// %s built on libpk/PKCTRMorphable.h (%s) since %s, 2026-12-23; a local model stood here under the name %s.'%(does.replace(' is','\'s class is').replace(' are',"' class is") if 0 else does,what,K,loc))
    t='\n'.join(cm)+'\n'+('#define FABLE_RETAIL_LIBPK_CONTAINER_INTERFACE_ONLY\n' if a in OWNBASE else '')+'#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23\n#include "libpk/PKCTRMorphable.h"\n\n'+'\n'.join(L[k:])
    if loc=='CMember_00c185b0': assert t.count('m_value(argument)')==1,a; t=t.replace('m_value(argument)','m_value((long)argument)')
    if a in('00c10400','00c104f0'):
        n=t.count('return m_pImpl->GetFirst();'); assert n in(1,2),a; t=t.replace('return m_pImpl->GetFirst();','return static_cast<CListItem*>(m_pImpl->GetFirst());')
        t=t.replace('bool Remove(CListItem* item) { return m_pImpl->Remove(this, item); }','void Remove(CListItem* item) { m_pImpl->Remove(this, item); }')
    open(p,'w',newline='').write(t)
D='#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23\n#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT\n'
HOME={
'00c17b10':'''// PKCTRMorphable::~PKCTRMorphable() -- deletes the container it holds at +4 (a tree or an array) through the interface's virtual destructor
// Leaf: ??1PKCTRMorphable@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C17B10, 86 bytes. Slot 14 of the table 0x012B2DEC reaches it through 0x00C18A20.
// Identity: descriptive, libpk has no PDB or RTTI. The table 0x012B2DEC is that of libpk/PKCTRMorphable.h, whose other 14 slots are landed; its functions log as
//   ".\\\\PKCTRMorphable.cpp", and libpk names its classes after their files.
// Naming (KIT, 2026-12-23): it stood as ??1CPixelShaderData@@QAE@XZ, a propagated label. CPixelShaderData is a class of the engine with its own table 0x0129D58C
//   (RTTI) and its own destructor 0x00A5EC10.
// Shape: the interface's empty inline destructor stores its table 0x012B2DB0 at the end; EH state 0 covers the body and its funclet 0x01211F10 calls that destructor's copy.
// TU: the unit also emits, pick-any, 0x00C17AD0, 0x00C17AF0 and 0x00C18A20; those three rows are Option S thin rows of this one.
'''+D+'''#include "libpk/PKCTRMorphable.h"

PKCTRMorphable::~PKCTRMorphable()
{
    if (Implementation) {
        delete Implementation;
        Implementation = 0;
    }
}
''',
'00c185b0':'''// PKCTRMorphable::PKCTRMorphable(long mode) -- makes the container it holds at +4: a red-black tree when mode is not 0, else a sorted array; logs "Error: EMEM" when there is no memory
// Leaf: ??0PKCTRMorphable@@QAE@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C185B0, 278 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. It stores the table 0x012B2DEC, that of libpk/PKCTRMorphable.h, and logs as ".\\\\PKCTRMorphable.cpp(12)".
// Naming (KIT, 2026-12-23): it stood as ??0CMorphableNode_00c185b0@@QAE@J@Z, and its callers knew it under five more names.
// Callees: PKCTRRedblackTree::PKCTRRedblackTree 0x00C194F0, PKCTRArray::PKCTRArray 0x00C32BA0, the CString appenders and CDebugBreak 0x00C16750.
// Shape: the interface's own table store is dead and dropped; its inline destructor gives the frame EH state 0.
'''+D+'''#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRARRAY_CTOR
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/PKCTRMorphable.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCTRArray.h"
#include "engine/CString.h"

PKCTRMorphable::PKCTRMorphable(long mode)
    : Implementation(0)
{
    Implementation = mode ? (PKCContainer_00c17b70*)new PKCTRRedblackTree(0) : (PKCContainer_00c17b70*)new PKCTRArray(0);
    if (Implementation == 0) {
        {
            CString line;
            line << ".\\\\PKCTRMorphable.cpp" << "(" << 12L << ") : " << "Error: EMEM" << "\\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
}
''',
'00c18a20':'''// PKCTRMorphable::`scalar deleting destructor'(unsigned int flags) -- slot 14 of the table 0x012B2DEC: the destructor 0x00C17B10, then operator delete when bit 0 of flags is set
// Leaf: ??_GPKCTRMorphable@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C18A20, 30 bytes.
// Naming (KIT, 2026-12-23): it stood as the hand-written ?ScalarDeletingDestructor@CPixelShaderData@@QAEPAXI@Z, a propagated label. It is the compiler's own function,
//   emitted with the table by the unit of the destructor, included below with no code of its own.
''',
'00c17ad0':'''// PKCContainer_00c17b70::~PKCContainer_00c17b70() -- the empty destructor of libpk's container interface: stores its table 0x012B2DB0
// Leaf: ??1PKCContainer_00c17b70@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C17AD0, 7 bytes. Only unwind funclets jump to it (0x01211F10 and those of the constructors): everywhere else it is inlined
//   (0x00C17AF0, 0x00C17B10, 0x00C19250, 0x00C32BF0).
// Naming (KIT, 2026-12-23): it stood as ??1T@@QAE@XZ. The class is that of libpk/PKCTRList.h (descriptive); the table names it.
// TU: inline in the header, so every unit that needs it emits a pick-any copy; this row is an Option S thin row of the unit of 0x00C17B10, included below with no code of its own.
''',
'00c17af0':'''// PKCContainer_00c17b70::`scalar deleting destructor'(unsigned int flags) -- slot 14 of the interface's own table 0x012B2DB0, whose other 14 slots are _purecall
// Leaf: ??_GPKCContainer_00c17b70@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C17AF0, 31 bytes: the inline destructor's table store, then operator delete when bit 0 of flags is set.
// Naming (KIT, 2026-12-23): it stood as ??_GCVtable_012b2db0@@UAEPAXI@Z, named by address. The class is that of libpk/PKCTRList.h (descriptive).
//   It is the compiler's own function, emitted with the table by the unit of 0x00C17B10, included below with no code of its own.
'''}
def main():
    headers.run('.')
    for loc,v in LOCAL.items():
        for a in v: caller(a,loc)
    for a,t in HOME.items():
        t=t.replace('KIT',K)
        if a in('00c18a20','00c17ad0','00c17af0'): t+=inc('00c17b10')
        open(row(a),'w',newline='').write(t)
    headers.sub(row('00c19250'),'#define FABLE_RETAIL_LIBPK_CONTAINER_DTOR_INLINE\n','#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT\n')
    headers.sub(row('00c19250'),'//   FABLE_RETAIL_LIBPK_CONTAINER_DTOR_INLINE: the interface destructor is inline (stores 0x012B2DB0), as at retail ??_G 0x00C17AF0.\n','//   FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT: the interface destructor is inline (stores 0x012B2DB0), as at retail ??_G 0x00C17AF0, and its table has _purecall in slots 0 to 13.\n')
    tests.main()
if __name__=='__main__': main()
