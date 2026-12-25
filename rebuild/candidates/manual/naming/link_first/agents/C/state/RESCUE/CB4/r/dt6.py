"""dt6.py [ROW...]: rows of definition classes with a local class chain: the chain goes out, the shared header comes in; everything else of the text stays -> in/C_DEFTAB_6/src"""
import re,glob,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; O=L+'in/C_DEFTAB_6/'
BASE={'CResourceList','CResource','CDefPointeeBase','CDefinitionManager','CDefClassBase','CSubDefClassBase','CParentDefClassBase','CDefinitionBase','CCardDefBase','CDefString','CShopItem','C2DVector','CBase_009fc550'}
D='DEF_CLASS_BASE'
SPEC={ # row: class, switches, text put behind the include
 '007d10f0':('CShoveHaPennyRegionDef',[D,'CSUBDEFCLASSBASE_COPY_FORCEINLINE','DEF_CLASS_BASE_CTORS','CDEFCLASSBASE_CTOR_SUBDEF_FRIEND','CSUBDEFCLASSBASE_CTOR_INLINE'],''),
 '007d10c0':('CPrizeScoreDef',[D,'CSUBDEFCLASSBASE_COPY_FORCEINLINE','DEF_CLASS_BASE_CTORS','CDEFCLASSBASE_CTOR_SUBDEF_FRIEND','CSUBDEFCLASSBASE_CTOR_INLINE'],''),
 '007d22f0':('CShoveHaPennyRegionDef',[D,'CSUBDEFCLASSBASE_COPY_FORCEINLINE'],''),'007d2370':('CShoveHaPennyRegionDef',[D,'CSUBDEFCLASSBASE_COPY_FORCEINLINE'],''),'007d23b0':('CShoveHaPennyRegionDef',[D,'CSUBDEFCLASSBASE_COPY_FORCEINLINE'],''),'007d24f0':('CShoveHaPennyRegionDef',[D,'CDEFCLASSBASE_IMPLICIT_ASSIGN','CDEFPOINTEEBASE_INLINE_COPY_PASS33','CSUBDEFCLASSBASE_COPY_FORCEINLINE'],''),
 '007d26e0':('CShoveHaPennyRegionDef',[D,'CSUBDEFCLASSBASE_COPY_FORCEINLINE','DEF_CLASS_BASE_CTORS','CDEFCLASSBASE_CTOR_SUBDEF_FRIEND','CSUBDEFCLASSBASE_CTOR_INLINE'],''),
 '004eaf7e':('CShoveHaPennyRegionDef',[D,'CSUBDEFCLASSBASE_COPY_FORCEINLINE','CSHOVEHAPENNYREGIONDEF_COPY_FORCEINLINE'],''),'004eac30':('CPrizeScoreDef',[D,'CSUBDEFCLASSBASE_COPY_FORCEINLINE','CPRIZESCOREDEF_COPY_FORCEINLINE'],''),'004edb3e':('CPrizeScoreDef',[D,'CPRIZESCOREDEF_ASSIGN_FORCEINLINE','CSUBDEFCLASSBASE_COPY_FORCEINLINE'],''),'004edc9b':('CPrizeScoreDef',[D,'CSUBDEFCLASSBASE_COPY_FORCEINLINE'],''),
 '004e9c39':('CShopItemDef',[D,'CSUBDEFCLASSBASE_COPY_FORCEINLINE','CSHOPITEMDEF_COPY_FORCEINLINE','CSHOPITEMDEF'],''),'004ed161':('CShopItemDef',[D,'CSHOPITEMDEF_ASSIGN_FORCEINLINE','CSUBDEFCLASSBASE_COPY_FORCEINLINE','CSHOPITEMDEF_COPY_FORCEINLINE','CSHOPITEMDEF'],''),
 '004eb864':('CMultiStaticMeshEntryDef',[D,'CSUBDEFCLASSBASE_COPY_FORCEINLINE','CMULTISTATICMESHENTRYDEF'],''),
 '004ebdf1':('CCardPositionsDef',[D,'CCARDPOSITIONSDEF_IMPLICIT_DTOR','CCARDPOSITIONSDEF_COPY_FORCEINLINE','STLP_CONSTRUCT_FASTCALL','STLP_VECTOR_COPY_DECL_ONLY'],''),'004f9df8':('CCardPositionsDef',[D,'CCARDPOSITIONSDEF_IMPLICIT_DTOR','STLP_VECTOR_ASSIGN','STLP_VECTOR','STLP_VECTOR_OVERFLOW_DECL_ONLY','STLP_VECTOR_COPY_DECL_ONLY','STLP_FALSE_TAG_POD','STLP_RANDOM_ACCESS_COPY_BACKWARD','THEME_FILL_HELPERS_PASS30','STLP_UNINITIALIZED_FILL_N_DECL_ONLY','STLP_CONSTRUCT_FASTCALL','STLP_CONSTRUCT_FASTCALL_DECL','STLP_UNINIT_COPY_FORCEINLINE','CCARDPOSITIONSDEF_COPY_FORCEINLINE','CCARDPOSITIONSDEF_ASSIGN_FORCEINLINE'],''),
 '007d7a00':('CCardDef',[D,'CCHARSTRING','CDEFSTRINGTABLE','CPARENTDEFCLASSBASE','DEF_CLASS_BASE_CTORS','CVECTORMAP_CTOR','CCARDDEF_CTOR_PASS29','CCARDDEF_COPY_EMISSION_PASS33','STLP_CONSTRUCT_FASTCALL','STLP_CONSTRUCT_FASTCALL_DECL'],''),
 '00f2d270':('CFeatDef',[D,'CFEATDEF_IMPLICIT_DTOR','CSUBDEFCLASSBASE_COPY_FORCEINLINE','CCHARSTRING','CDEFSTRINGTABLE'],''),
}
def cpy(c,r,m,b='CSubDefClassBase',b2='CDefClassBase'):
    return f'''#ifdef FABLE_RETAIL_{c.upper()}_COPY_FORCEINLINE
    // Inline-budget opt-in (row {r} std::_Construct): the body of the compiler's own copy constructor, forced; Fable.exe expands it there.
public:
    FABLE_FORCEINLINE {c}(const {c}& other) : {b}(other), '''+', '.join(f'{x}(other.{x})' for x in m)+''' { }
#endif
#ifdef FABLE_RETAIL_'''+c.upper()+f'''_ASSIGN_FORCEINLINE
    // Inline-budget opt-in (row {ASG[c]}): the body of the compiler's own assignment, forced; Fable.exe expands it in the fill loop.
public:
    FABLE_FORCEINLINE {c}& operator=(const {c}& other) {{ {b2}::operator=(other); '''+' '.join(f'{x} = other.{x};' for x in m)+''' return *this; }
#endif
'''
ASG={'CShoveHaPennyRegionDef':'0x007D24F0 std::vector::_M_fill_insert','CPrizeScoreDef':'0x004EDB3E std::vector::_M_fill_insert','CShopItemDef':'0x004ED161 std::vector::_M_fill_insert','CCardPositionsDef':'0x004F9DF8 std::vector::_M_fill_insert'}
def split(t):
    "top-level pieces: (kind,text)"
    out=[]; i=0; n=len(t)
    while i<n:
        m=re.compile(r'[ \t]*(//[^\n]*|#(?:[^\n]*\\\n)*[^\n]*|)\n').match(t,i)
        if m: out.append(('L',m.group(0))); i=m.end(); continue
        j=i; d=0; br=False
        while j<n:
            c=t[j]
            if t.startswith('//',j): j=t.index('\n',j); continue
            if c=='{': d+=1; br=True
            elif c=='}':
                d-=1
                if d==0:
                    k=j+1
                    m2=re.compile(r'\s*;').match(t,k)
                    if m2: k=m2.end()
                    j=k; break
            elif c==';' and d==0: j+=1; break
            j+=1
        e=t.find('\n',j); e=n if e<0 else e+1
        out.append(('D',t[i:e])); i=e
    return out
def strip(t,c):
    B=BASE|{c}; P=split(t); keep=[]
    for k,x in P:
        s=re.sub(r'//[^\n]*','',x)
        m=re.match(r'\s*(?:class|struct)\s+(?:__declspec\(novtable\)\s+)?(\w+)',s)
        if k=='D' and m and m.group(1) in B: continue
        m=re.match(r'\s*(?:inline |__declspec\(noinline\) )*(\w+)::\1\(',s)
        if k=='D' and m and m.group(1) in B-{'CFeatDef'}: continue
        if k=='L' and re.match(r'\s*#pragma pack',x): continue
        keep.append(x)
    return ''.join(keep)
for r in sys.argv[1:] or SPEC:
    c,sw,ex=SPEC[r]; old=open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read()
    m=re.match(r'((?://[^\n]*\n|\n)*)',old); head,body=m.group(1),old[m.end():]
    body=strip(body,c)
    if r=='004ebdf1':
        body='''#pragma optimize("s", on)
namespace std {
template void __fastcall _Construct<CCardPositionsDef, CCardPositionsDef>(CCardPositionsDef* __p, const CCardPositionsDef& __val);
}
'''; head=re.sub(r'// Leaf: .*','// Leaf: ??$_Construct@VCCardPositionsDef@@V1@@std@@YIXPAVCCardPositionsDef@@ABV1@@Z',head)
    if r=='004f9df8':
        body='''#pragma optimize("y", off)
#pragma optimize("s", on)
namespace std {
template <> CCardPositionsDef* FABLE_FASTCALL __copy_backward_ptrs(CCardPositionsDef* first, CCardPositionsDef* last, CCardPositionsDef* result,
                                                                   const __false_type&);                    // 0x004F9F62
// Inline-budget: STLport's body, forced; Fable.exe expands both calls.
template <> FABLE_FORCEINLINE void fill(CCardPositionsDef* first, CCardPositionsDef* last, const CCardPositionsDef& value)
{
    for (; first != last; ++first)
        *first = value;
}
}

template void std::vector<CCardPositionsDef>::_M_fill_insert(CCardPositionsDef*, unsigned int, const CCardPositionsDef&);
'''
    if r=='007d7a00':
        body=body[body.index('namespace {'):]; BASE.discard('CCardDef')
    if r=='00f2d270': body=body.replace(': CDefClassBase(other)',': CSubDefClassBase(other)')
    if r=='004e9c39':
        i=body.index('void __fastcall Construct_ShopItemDef'); body=body[:i]+'''namespace std {
template <class _T1, class _T2> void __fastcall _Construct(_T1* __p, const _T2& __val)
{
    new (__p) _T1(__val);
}
template void __fastcall _Construct<CShopItemDef, CShopItemDef>(CShopItemDef* __p, const CShopItemDef& __val);
}
'''; head=re.sub(r'// Leaf: .*','// Leaf: ??$_Construct@VCShopItemDef@@V1@@std@@YIXPAVCShopItemDef@@ABV1@@Z',head)
    opts=re.findall(r'#pragma optimize\("[a-z]*",\s*(?:on|off)\)[^\n]*\n',body.split('namespace')[0])
    pre,rest=body,''
    b=body
    for o in opts: b=b.replace(o,'',1)
    b=b.replace('#include "fable_compiler.h"\n','')
    inc='engine/%s.h'%c
    b=b.replace('#pragma inline_depth(0)\n','').replace('#pragma inline_depth()\n','')
    if r.startswith('007d'):      # a unit compiled for speed: the class's deleting destructor is one for size (its home stands in a definition module)
        x='(other)'
        ex=ex+f'''
#pragma optimize("s", on)
namespace {{
// Fidelity: scaffolding, not retail. Never called. VC7.1 writes the deleting destructor with the setting of the first function that uses the class table;
// the one of Fable.exe is written for size.
{c}* FirstUse({'' if x=='()' else f'const {c}& other'}) {{ return new {c}{x}; }}
}}
#pragma optimize("", on)
'''
    if ('optimize("s"' in ''.join(opts)) and c!='CCardPositionsDef': opts=['''
namespace {
// Fidelity: scaffolding, not retail. Never called; it stands before the pragma, so that VC7.1 writes the copy constructor and the deleting destructor of the
// base with the setting of their homes.
void FirstUse(CSubDefClassBase* object, const CSubDefClassBase& other) { object->CSubDefClassBase::CSubDefClassBase(other); }
}
''']+opts
    if r=='007d24f0':
        ex='''
#pragma optimize("s", on)
// The body of the landed home 0x0046644C (the shared header declares it): with it VC7.1 sees that the construction of x_copy leaves the vector alone.
inline __declspec(noinline) CDefClassBase::CDefClassBase(const CDefClassBase& other)
    : CDefPointeeBase(other), PDefManager(other.PDefManager), GlobalIndex(other.GlobalIndex),
      Setup(other.Setup), Template(other.Template), DefaultValsApplied(other.DefaultValsApplied)
{
}
#pragma optimize("", on)
'''+ex
    if r=='007d7a00': head+='#define FABLE_PDCB_TYPED_MEMBERS\n'; pre7='#include "fable_string.h"\n#include "stlport/fable_containers.h"\n#include "engine/CDefString.h"\n#include "engine/CVectorMap.h"\n'
    t=head+''.join(f'#define FABLE_RETAIL_{x}\n' for x in sw)+('#include "fable_compiler.h"\n' if any('FORCEINLINE' in x for x in sw) else '')+f'#include "{inc}"\n'+''.join(opts)+ex+'\n'+b.lstrip('\n')
    if r=='004edb3e':
        t=t.replace('#pragma optimize("y", off)\n',f'''namespace {{
// Fidelity: scaffolding, not retail. Never called; it stands before the "y" pragma, so that VC7.1 writes the copy constructor and the deleting destructor of the
// class without a frame, as their homes 0x004EDC9B and 0x004EAC59 have none.
void FirstUse({c}* object, const {c}& other) {{ object->{c}::{c}(other); }}
}}
#pragma optimize("y", off)
''')
    if r=='007d7a00': t=t.replace(f'#include "{inc}"\n',pre7+f'#include "{inc}"\n').replace('#pragma optimize("", on)\n','')
    if r=='004ebdf1':
        t=t.replace(f'#include "{inc}"\n','#include "stlport/fable_containers.h"\n#include "engine/C2DVector.h"\nnamespace std {\ntemplate <> vector<C2DVector>::~vector();                    // 0x00440D60: called, so that the deleting destructor is the one of 0x004EBE96\n}\n'+f'#include "{inc}"\n')
    if opts and r[:4]!='007d' and (c.upper()+'_COPY_FORCEINLINE' in sw or c.upper()+'_ASSIGN_FORCEINLINE' in sw):      # the class's own inline functions belong to the size setting, those of the base to the other one
        t=t.replace(f'#include "{inc}"\n'+opts[0],'#include "engine/CSubDefClassBase.h"\n'+next(x for x in opts if x.startswith('#pragma optimize("s"'))+f'#include "{inc}"\n')
        for x in opts[1:]:
            if x.startswith('#pragma optimize("s"'): t=t.replace(f'#include "{inc}"\n'+x,f'#include "{inc}"\n')
    open(O+'src/'+r+'.cpp','w').write(re.sub(r'\n{3,}','\n\n',t))
open(O+'hdr/CShoveHaPennyRegionDef.h','w').write('''#ifndef FABLE_ENGINE_CSHOVEHAPENNYREGIONDEF_H
#define FABLE_ENGINE_CSHOVEHAPENNYREGIONDEF_H
// CShoveHaPennyRegionDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x0124383C): one region of the shove ha'penny board. Members and functions
// from the class record of Ego_r.pdb and FableWin.pdb; sizeof 0x30 (GetSizeofClass 0x004EAFA3). Both records mark the constructors, the destructor and
// the assignment as compiler-generated, so the class declares none.
// Needs FABLE_RETAIL_DEF_CLASS_BASE (engine/CSubDefClassBase.h).
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
class CPersistContext;
class CShoveHaPennyRegionDef : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                  // slot 18 0x007D0070
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004EAFC9
    virtual unsigned long GetSizeofClass();                   // slot 20 0x004EAFA3
    float Start;                                              // +0x28
    float Score;                                              // +0x2c
'''+cpy('CShoveHaPennyRegionDef','0x004EAF7E',('Start','Score'))+'''};
FABLE_STATIC_ASSERT(sizeof(CShoveHaPennyRegionDef) == 0x30);
#endif
''')

H='rebuild/include/engine/'
def sub(t,a,b): assert t.count(a)==1,a; return t.replace(a,b)
h=open(H+'CSubDefClassBase.h').read(); a='#if defined(FABLE_RETAIL_CSUBDEFCLASSBASE_DECLARED_DTOR)'
open(O+'hdr/CSubDefClassBase.h','w').write(sub(h,a,"""#ifdef FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
    // Inline-budget opt-in (rows 0x004EB864, 0x004EDC9B, 0x004663E7 and the _Construct rows 0x004EAC30, 0x004EAF7E, 0x004E9C39): the body of the compiler's own
    // copy constructor, forced. In a unit compiled for size VC7.1 calls it, where Fable.exe calls ??0CDefClassBase@@QAE@ABV0@@Z 0x0046644C in place.
    FABLE_FORCEINLINE CSubDefClassBase(const CSubDefClassBase& other) : CDefClassBase(other) { }
#endif
"""+a))

def tail(c,r,m,end,*b):
    h=open(H+c+'.h').read(); open(O+f'hdr/{c}.h','w').write(sub(h,end,cpy(c,r,m,*b)+end))
tail('CPrizeScoreDef','0x004EAC30',('Score','Mult'),'};\nFABLE_STATIC_ASSERT(sizeof(CPrizeScoreDef)')
tail('CShopItemDef','0x004E9C39',('Type','Item'),'};\nFABLE_STATIC_ASSERT_AT(20,')
tail('CCardPositionsDef','0x004F9DF8 std::vector::_M_fill_insert and row 0x004EBDF1',('Offset',),'};\nFABLE_STATIC_ASSERT(sizeof(CCardPositionsDef)','CParentDefClassBase','CParentDefClassBase')

q=O+'hdr/CCardPositionsDef.h'; h=open(q).read()
a='    virtual ~CCardPositionsDef();                       // slot 0'; i=h.index(a); j=h.index('\n',i)+1
open(q,'w').write(h[:i]+"""#ifdef FABLE_RETAIL_CCARDPOSITIONSDEF_IMPLICIT_DTOR
    // The destructor is the compiler's own: the deleting destructor 0x004EBE96 expands it (~vector 0x00440D60, ~CParentDefClassBase 0x00430300).
#else
"""+h[i:j]+'#endif\n'+h[j:])

def headof(r): m=re.match(r'((?://[^\n]*\n)*)',open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read()); return m.group(1)
def full(r,body,h=None): open(O+'src/'+r+'.cpp','w').write((h or headof(r))+body)
for r,c,e in (('00f28550','CArenaWaveDef','CArenaCreatureDef'),('00f28d90','CHeroSoulsWaveDef','CHeroSoulsCreatureDef'),('00f35170','CArenaRoundDef','CArenaWaveDef'),('00f35970','CHeroSoulsRoundDef','CHeroSoulsWaveDef'),('00f342b0','CFireHeartPatternDef','bool')):
    sw=['STLP_VECTOR_DTOR_OUTOFLINE','STLP_VECTOR_RESIZE_VALUE_DECL_ONLY','DEF_CLASS_BASE','CCHARSTRING','CDEFSTRINGTABLE','DEF_CLASS_BASE_CTOR_DECL','CSUBDEFCLASSBASE_CTOR_INLINE',c.upper()+'_IMPLICIT_DTOR']
    if e!='bool': sw.append(e.upper()+'_IMPLICIT_DTOR')
    else: sw[0]='PALETTE_BUILD_PASS30'
    if 'CHeroSoulsWaveDef' in (c,e): sw.append('CHEROSOULSWAVEDEF_DEF_VIRTUALS')
    full(r,''.join(f'#define FABLE_RETAIL_{x}\n' for x in sw)+'#include "fable_compiler.h"\n'+(f'#include "engine/{e}.h"\n' if e!='bool' else '')+f"""#include "engine/{c}.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"

namespace std {{
template <> _STLP_alloc_proxy<{e}*, {e}, allocator<{e}> >::_STLP_alloc_proxy(const allocator<{e}>&, {e}*);
}}

// Inline-budget: the constructor of the class record (both PDBs), forced; Fable.exe expands it down to the constructor of the allocator proxy.
FABLE_FORCEINLINE {c}::{c}() {{ }}

template <> inline void CPersistContext_TransferableVectorOfSubComponents<{c}>::Resize(long size)
{{
    std::vector<{c}>* vector = TransVector;
    vector->resize(size, {c}());
}}

namespace {{
// Fidelity: scaffolding, not retail. Never called: makes this object write the wrapper's class table and with it the function above as the pick-any copy.
void* ReferenceConstructor(std::vector<{c}>& value) {{ return new CPersistContext_TransferableVectorOfSubComponents<{c}>(value); }}
}}
""")
q=O+'hdr/CFireHeartPatternDef.h'
open(q,'w').write(sub(open(H+'CFireHeartPatternDef.h').read(),'    virtual ~CFireHeartPatternDef();\n',"""#ifndef FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_DTOR
    virtual ~CFireHeartPatternDef();
#endif  // Opt-in (row 0x00F342B0): the compiler's own destructor, which that row expands without a store of the class table.
"""))
import os
os.remove(O+'src/00f342b0.cpp'); os.remove(O+'hdr/CFireHeartPatternDef.h')   # R3_BACK.tsv

open(O+'hdr/CPersistContext_TransferableSubComponentGenericType.h','w').write("""#ifndef FABLE_ENGINE_CPERSISTCONTEXT_TRANSFERABLESUBCOMPONENTGENERICTYPE_H
#define FABLE_ENGINE_CPERSISTCONTEXT_TRANSFERABLESUBCOMPONENTGENERICTYPE_H
// CPersistContext_TransferableSubComponentGenericType: the interface that CPersistContext::TransferSubComponentLoadText and TransferSubComponentSaveText
// take (Ego_r.pdb, FableWin.pdb and Ego_d.pdb name the class). Three pure virtuals in the order of the class table 0x012338FC of its one derived class in
// Fable.exe; the names are those of the overrides in Ego_r.pdb and FableWin.pdb (SetDefaulValsApplied without the t: the PDB spelling).
#include "rebuild_abi.h"
class CPersistContext;
class CPersistContext_TransferableSubComponentGenericType {
public:
    virtual void Transfer(CPersistContext&) = 0;
    virtual bool AreDefaultValsApplied() = 0;
    virtual void SetDefaulValsApplied(bool) = 0;
};
FABLE_STATIC_ASSERT(sizeof(CPersistContext_TransferableSubComponentGenericType) == 4);
#endif
""")
open(O+'hdr/CPersistContext_TransferableSubComponent.h','w').write("""#ifndef FABLE_ENGINE_CPERSISTCONTEXT_TRANSFERABLESUBCOMPONENT_H
#define FABLE_ENGINE_CPERSISTCONTEXT_TRANSFERABLESUBCOMPONENT_H
// CPersistContext_TransferableSubComponent<T>: the wrapper that CPersistContext::TransferSubComponent<T> hands to the text loader and the text writer.
// Ego_r.pdb and FableWin.pdb name the three private overrides for T = CTCNoiseDef (class table 0x012338FC: 0x00455FA0, 0x00455FA8, 0x00455FB4), FableWin.pdb
// also the constructor. Ego_r.pdb: member at +4. Needs FABLE_RETAIL_DEF_CLASS_BASE (T is a CDefClassBase).
#include "engine/CPersistContext_TransferableSubComponentGenericType.h"
template <class T> class CPersistContext_TransferableSubComponent : public CPersistContext_TransferableSubComponentGenericType {
public:
    CPersistContext_TransferableSubComponent(T& value) : TransSubComponent(&value) { }
private:
    virtual void Transfer(CPersistContext& context) { TransSubComponent->Transfer(context); }
    virtual bool AreDefaultValsApplied() { return TransSubComponent->AreDefaultValsApplied(); }
    virtual void SetDefaulValsApplied(bool value) { TransSubComponent->SetDefaultValsApplied(value); }
    T* TransSubComponent;                                     // +0x04
};
#endif
""")
h=open(H+'CPersistContext.h').read()
h=sub(h,"""#ifdef FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
""","""#ifdef FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERSUBCOMPONENT_NAMED
    // Retail opt-in (row 0x00455F3C): the named overload, Ego_r.pdb / FableWin.pdb ??$TransferSubComponent@VCTCNoiseDef@@@CPersistContext@@QAEXPBDAAVCTCNoiseDef@@@Z
    // (body below the class).
    template<class T> void TransferSubComponent(const char*,T&);
#endif
#ifdef FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
""")
h=sub(h,"""    void TransferSubComponentLoadText(const char*,CPersistContext_TransferableSubComponentGenericType&);
""","""    void TransferSubComponentLoadText(const char*,CPersistContext_TransferableSubComponentGenericType&);
#ifdef FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERSUBCOMPONENT_NAMED
    void TransferSubComponentSaveText(const char*,CPersistContext_TransferableSubComponentGenericType&);   // 0x009BADA0, protected in both PDBs
#endif
""")
h=sub(h,"""#ifdef FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS_NAMED
// Retail opt-in (chunk 1018): the shared body""","""#ifdef FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERSUBCOMPONENT_NAMED
// Retail opt-in (row 0x00455F3C): the body of the named TransferSubComponent<T>: the binary modes and MODE_CLEAR go to the component's own Transfer, the two
// text modes hand the wrapper to the text writer 0x009BADA0 and the text loader 0x009BBCC0.
#include "engine/CPersistContext_TransferableSubComponent.h"
template<class T> void CPersistContext::TransferSubComponent(const char* name,T& value)
{
    CheckCRC(name);
    long mode=Mode;
    if (mode!=MODE_LOAD_TEXT && mode!=MODE_SAVE_TEXT) {
        value.Transfer(*this);
    } else if (mode==MODE_SAVE_TEXT) {
        CPersistContext_TransferableSubComponent<T> item(value);
        TransferSubComponentSaveText(name,item);
    } else {
        CPersistContext_TransferableSubComponent<T> item(value);
        TransferSubComponentLoadText(name,item);
    }
}
#endif
#ifdef FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS_NAMED
// Retail opt-in (chunk 1018): the shared body""")
open(O+'hdr/CPersistContext.h','w').write(h)
def D(*x): return ''.join(f'#define FABLE_RETAIL_{i}\n' for i in x)
SC=D('DEF_CLASS_BASE','CCHARSTRING','CTCNOISEDEF_IMPLICIT_DTOR')
full('00455f3c',D('DEF_CLASS_BASE','CCHARSTRING','CTCNOISEDEF_IMPLICIT_DTOR','CPERSISTCONTEXT','CPERSISTCONTEXT_TRANSFERSUBCOMPONENT_NAMED')+"""#include "fable_string.h"
#include "engine/CTCNoiseDef.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "engine/CPersistContext.h"

template void CPersistContext::TransferSubComponent<CTCNoiseDef>(const char* name, CTCNoiseDef& value);
#pragma optimize("y", on)      // the wrapper's virtual functions, which VC7.1 writes at the end of the unit, have no frame (0x00455FA0, 0x00455FA8, 0x00455FB4)
""")
for r,m,a,w in (('00455fa0','Transfer','CPersistContext&','?Transfer@?$CPersistContext_TransferableSubComponent@VCTCNoiseDef@@@@EAEXAAVCPersistContext@@@Z'),('00455fa8','AreDefaultValsApplied','','?AreDefaultValsApplied@?$CPersistContext_TransferableSubComponent@VCTCNoiseDef@@@@EAE_NXZ'),('00455fb4','SetDefaulValsApplied','bool','?SetDefaulValsApplied@?$CPersistContext_TransferableSubComponent@VCTCNoiseDef@@@@EAEX_N@Z')):
    ty={'Transfer':'void','AreDefaultValsApplied':'bool','SetDefaulValsApplied':'void'}[m]
    sl={'Transfer':(0,8,'hands the call to the wrapped component (its slot 18)'),'AreDefaultValsApplied':(1,12,"reads the component's flag DefaultValsApplied (bit 2 of +0x24)"),'SetDefaulValsApplied':(2,22,"writes the component's flag DefaultValsApplied (bit 2 of +0x24)")}[m]
    full(r,('#pragma optimize("s", on)\n' if r=='00455fb4' else '')+SC+f"""#include "fable_string.h"
#include "engine/CTCNoiseDef.h"
#include "engine/CPersistContext_TransferableSubComponent.h"

template {ty} CPersistContext_TransferableSubComponent<CTCNoiseDef>::{m}({a});
""",f"""// CPersistContext_TransferableSubComponent<CTCNoiseDef>::{m}({a}) -- {sl[2]}
// Leaf: {w}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{r.upper()}, {sl[1]} bytes; slot {sl[0]} of the class table 0x012338FC, which CPersistContext::TransferSubComponent<CTCNoiseDef>
//   (0x00455F3C) stores into its wrapper. The three slots lie one behind the other (0x00455FA0, 0x00455FA8, 0x00455FB4).
// Name: Ego_r.pdb and FableWin.pdb.
""")

full('00630350',D('STLP_VECTOR','STLP_VECTOR_COPY_DECL_ONLY','CCHARSTRING','CDEFSTRINGTABLE','C2DVECTOR','DEF_CLASS_BASE','DEF_CLASS_BASE_CTORS','CPARENTDEFCLASSBASE','CVECTORMAP_CTOR','CUISTATEDEF_IMPLICIT_DTOR')+"""#define FABLE_PDCB_TYPED_MEMBERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"
namespace NUISystem {
CUIStateDef::CUIStateDef()
{
    GraphicIndex = 0;
    Position.X = 0.0f;
    Position.Y = 0.0f;
    StateChangeType = STATE_CHANGE_SIMULTANEOUS;
    Zoom.X = 1.0f;
    Zoom.Y = 1.0f;
    Colour.R = 1.0f;
    Colour.G = 1.0f;
    Colour.B = 1.0f;
    Colour.A = 1.0f;
    UpdateTime = -1.0f;
    StateChangeFlag = 7;
    LinearChange = false;
}
}
""",re.sub(r'// Leaf: .*','// Leaf: ??0CUIStateDef@NUISystem@@QAE@XZ',headof('00630350')))
open(O+'hdr/NSpeechGainManager_CDialogueLayerDef.h','w').write("""#ifndef FABLE_ENGINE_NSPEECHGAINMANAGER_CDIALOGUELAYERDEF_H
#define FABLE_ENGINE_NSPEECHGAINMANAGER_CDIALOGUELAYERDEF_H
// NSpeechGainManager::CDialogueLayerDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x0123543C): one gain layer of CGlobalDef::DialogueLayers. Members and
// functions from the class records of Ego_r.pdb and FableWin.pdb; sizeof 0x40 (GetSizeofClass 0x00466426).
// Needs FABLE_RETAIL_DEF_CLASS_BASE (engine/CSubDefClassBase.h).
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
class CPersistContext;
namespace NSpeechGainManager {
class CDialogueLayerDef : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                  // slot 18 0x0046651B
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x0046656A
    virtual unsigned long GetSizeofClass();                   // slot 20 0x00466426
    float ResponseTimeSecsAttack;                             // +0x28
    float ResponseTimeSecsRelease;                            // +0x2c
    float GainLevelHigh;                                      // +0x30
    float GainLevelMid;                                       // +0x34
    float GainLevelLow;                                       // +0x38
    float FocusShiftDistanceThreshold;                        // +0x3c
};
FABLE_STATIC_ASSERT(sizeof(CDialogueLayerDef) == 0x40);
}
#endif
""")
full('004663e7',D('DEF_CLASS_BASE','CSUBDEFCLASSBASE_COPY_FORCEINLINE')+"""#include "fable_compiler.h"
#include "engine/NSpeechGainManager_CDialogueLayerDef.h"

namespace {
// Fidelity: scaffolding, not retail. Never called; it stands before the pragma, so that VC7.1 writes the copy constructor and the deleting destructor of the
// base with the setting of their homes.
void FirstUse(CSubDefClassBase* object, const CSubDefClassBase& other) { object->CSubDefClassBase::CSubDefClassBase(other); }
}
#pragma optimize("s", on)

namespace {
void* ReferenceConstructor(const NSpeechGainManager::CDialogueLayerDef& other) { return new NSpeechGainManager::CDialogueLayerDef(other); }
}
""")
