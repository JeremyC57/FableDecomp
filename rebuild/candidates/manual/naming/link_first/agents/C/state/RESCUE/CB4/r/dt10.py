raise SystemExit("do not rerun: in/C_DEFTAB_10/src was edited by hand after 01:50")
"""dt10.py: in/C_DEFTAB_10 -- CTargetingDef, CTrapDef, CMaterialDef, CClockDef (new header), NUISystem::CUIMiscThingsDef: constructors, deleting destructors, Alloc (run from wt_coord)"""
import glob,re,os,shutil
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB4/'; I=L+'in/C_DEFTAB_10/'
def pdb(sym):
    o=[]
    for n,f in(('Ego_r.pdb','egor_pdb_names'),('FableWin.pdb','fablewin_pdb_names'),('Ego_d.pdb','egod_carved_names')):
        for l in open(f'ghidra_out/{f}.tsv',errors='replace'):
            p=l.rstrip('\n').split('\t')
            if len(p)>1 and p[1]==sym: o.append(f'{n} 0x{p[0].upper()}'); break
    return ', '.join(o)
SH='// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line\'s setting.\n'
MAPSW=['STLP_MAP','STLP_MAP_CTOR_NOINLINE','STLP_TREE_CTOR_DTOR_OUTOFLINE']
def ctor(a,ln,C,tab,sw,inc,what,members):
    s=f'??0{C}@@QAE@XZ'
    t=f'''// {C}::{C}() -- {what}
// Leaf: {s}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {ln} bytes.
// Name: {pdb(s)}. It stores the class table 0x{tab.upper()} (RTTI name {C}).
// Class: engine/{C}.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
{members}{SH}'''+''.join(f'#define FABLE_RETAIL_{x}\n' for x in sw)+''.join(f'#include "{x}"\n' for x in inc)+f'''#pragma optimize("s", on)

{C}::{C}()
{{
}}
'''
    open(I+f'src/{a}.cpp','w').write(t)
def sdd(a,ln,C,tab,ca,path,unit='its constructor',cls=None):
    q=cls or C; s=f'??_G{q}@@UAEPAXI@Z'; p=pdb(s) or pdb(s.replace('??_G','??_E')); f='' if pdb(s) or not p else ' (there in the vector form)'; n=p.count('0x')
    nm=f'written by the compiler; {p}{f}{" (one PDB)" if n==1 else ""} has it' if n==1 else f'written by the compiler; {p}{f} have it' if n else 'written by the compiler (in no PDB name set)'
    open(I+f'src/{a}.cpp','w').write(f'''// {C}::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x{tab.upper()}: run the destructors of the members and of the base, then free the object when flag bit 0 is set
// Leaf: {s}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {ln} bytes.
// Name: {nm}.
// TU: VC7.1 writes it beside the class table, in the unit of {unit} 0x{ca.upper()}, included below with no code of its own (Option S).
#include "../src/compiled/{path}"
''')
B=['CCHARSTRING','CDEFSTRINGTABLE','DEF_CLASS_BASE']
ctor('004538cb',26,'CTargetingDef','01232d84',B+MAPSW+['CTARGETINGDEF_ALLOC','CTARGETINGDEF_RTTI_DECLS','CTARGETINGDEF_DEF_OVERRIDES'],['fable_string.h','engine/ETargetingType.h','engine/CTargetingDef.h'],
     'the CSubDefClassBase base, this def\'s vtable, then the constructor of TargetingRanges (0x00453429)','')
ctor('004e3e2a',30,'CTrapDef','01243054',B+MAPSW+['CTRAPDEF_ALLOC','CTRAPDEF_CTOR_DECL'],['fable_string.h','engine/CTrapDef.h'],'the CSubDefClassBase base, this def\'s vtable, then the constructors of Sound (0x00430345) and TriggerHelperName','')
ctor('00455cd1',81,'CMaterialDef','012336dc',['CCHARSTRING','CDEFSTRING','CDEFSTRINGTABLE','DEF_CLASS_BASE','STLP_VECTOR','STLP_VECTOR_DTOR_OUTOFLINE']+MAPSW+['CMATERIALDEF_ALLOC','CMATERIALDEF_RTTI_DECLS','CMATERIALDEF_DEF_OVERRIDES'],
     ['fable_string.h','stlport/fable_containers.h','engine/CBlendedParticleEffectSet.h','engine/CMaterialDef.h'],'the CParentDefClassBase base, this def\'s vtable, five empty vectors, then the constructor of BlendedSwordHitEffects (0x0045336D)','')
sdd('0045470e',49,'CTargetingDef','01232d84','004538cb','00/45/CTargetingDef_CTargetingDef_004538cb.cpp')
sdd('004e5eec',49,'CTrapDef','01243054','004e3e2a','00/4e/CTrapDef_CTrapDef_004e3e2a.cpp')
# CClockDef: new header; Alloc's unit writes the implicit constructor
open(I+'hdr/CClockDef.h','w').write('''#ifndef FABLE_ENGINE_CCLOCKDEF_H
#define FABLE_ENGINE_CCLOCKDEF_H
// CClockDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x01242C34): the definition of a clock. Members and functions from the class record of Ego_r.pdb and FableWin.pdb;
// the map is 12 bytes in Fable.exe (16 in Ego_r.pdb), so HandType stands at +0x34; sizeof 0x38 (GetSizeofClass 0x004E3828).
// Needs FABLE_RETAIL_CCHARSTRING and FABLE_RETAIL_DEF_CLASS_BASE.
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_map.h"
class CPersistContext;
#ifdef _MSC_VER
enum EClockHandType;                                          // the enumerators are not needed here
#else
enum EClockHandType { };
#endif
class CClockDef : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                  // slot 18 0x004E448D
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004E444B
    virtual unsigned long GetSizeofClass();                   // slot 20 0x004E3828
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x004E4477
    std::map<CCharString, long> Sound;                        // +0x28
    EClockHandType HandType;                                  // +0x34
#ifdef FABLE_RETAIL_CCLOCKDEF_ASSIGN_DECL
    // The assignment as a function of its own (0x004E4450), for the units that call or write it.
    CClockDef& operator=(const CClockDef&);
#endif
};
FABLE_STATIC_ASSERT(sizeof(CClockDef) == 0x38);
FABLE_STATIC_ASSERT(offsetof(CClockDef, HandType) == 0x34);
#endif
''')
H='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n'
def head(a,ln,C,sym,what,extra=''):
    return f'''// {what}
// Leaf: {sym}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {ln} bytes.
// Name: {pdb(sym)}.
{extra}'''
C='CClockDef'
open(I+'src/004e4477.cpp','w').write(head('004e4477',22,C,'?Alloc@CClockDef@@SIPAVCDefClassBase@@XZ','CClockDef::Alloc() -- factory of the definition class: new CClockDef','// Identity: push 0x38 = sizeof(CClockDef); the constructor 0x004E380E, which it reaches by a jump, stores the class table 0x01242C34 of CClockDef (RTTI).\n// Class: engine/CClockDef.h. The default constructor (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.\n'+SH)
 +H+''.join(f'#define FABLE_RETAIL_{x}\n' for x in MAPSW)+'#include "engine/CClockDef.h"\n#pragma optimize("s", on)\n\nCDefClassBase* FABLE_FASTCALL CClockDef::Alloc()\n{\n    return new CClockDef;\n}\n')
open(I+'src/004e380e.cpp','w').write(f'''// CClockDef::CClockDef() -- the CSubDefClassBase base, this def's vtable, then the constructor of Sound (0x00430345)
// Leaf: ??0CClockDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E380E, 26 bytes.
// Name: {pdb('??0CClockDef@@QAE@XZ')}. It stores the class table 0x01242C34 (RTTI name CClockDef).
// TU: the compiler writes this constructor itself, in the unit of Alloc 0x004E4477, included below with no code of its own (Option S).
#include "../src/compiled/00/4e/CClockDef_Alloc_004e4477.cpp"
''')
sdd('004e4552',49,'CClockDef','01242c34','004e4477','00/4e/CClockDef_Alloc_004e4477.cpp','Alloc')
open(I+'src/004e3828.cpp','w').write(head('004e3828',6,C,'?GetSizeofClass@CClockDef@@UAEKXZ','CClockDef::GetSizeofClass() -- the size of the definition class, 0x38 (slot 20 of the class table 0x01242C34)')+H+'#include "engine/CClockDef.h"\n\nunsigned long CClockDef::GetSizeofClass()\n{\n    return sizeof(CClockDef);\n}\n')
open(I+'src/004e444b.cpp','w').write(head('004e444b',5,C,'?Copy@CClockDef@@UAEXPBVCDefClassBase@@@Z','CClockDef::Copy(const CDefClassBase*) -- assign another definition of this class (slot 19 of the class table 0x01242C34); a jump to the assignment 0x004E4450')+H+'#define FABLE_RETAIL_CCLOCKDEF_ASSIGN_DECL\n#include "engine/CClockDef.h"\n\nvoid CClockDef::Copy(const CDefClassBase* other)\n{\n    *this = *(const CClockDef*)other;\n}\n')
open(I+'src/004e4450.cpp','w').write(head('004e4450',39,C,'??4CClockDef@@QAEAAV0@ABV0@@Z','CClockDef::operator=(const CClockDef&) -- the base part, the map Sound (the assignment of its tree, 0x00432B38), then HandType')+H+'#define FABLE_RETAIL_CCLOCKDEF_ASSIGN_DECL\n#include "engine/CClockDef.h"\n#pragma optimize("s", on)\n\nCClockDef& CClockDef::operator=(const CClockDef& other)\n{\n    CDefClassBase::operator=(other);\n    Sound = other.Sound;\n    HandType = other.HandType;\n    return *this;\n}\n')
open(I+'src/004e448d.cpp','w').write(head('004e448d',33,C,'?Transfer@CClockDef@@UAEXAAVCPersistContext@@@Z','CClockDef::Transfer(CPersistContext&) -- move the members Sound and HandType through a persist context (slot 18 of the class table 0x01242C34)')+H+'''#include "engine/CClockDef.h"
#pragma optimize("s", on)
class CPersistContext {
public:
    template <class V, class K> void TransferMap(std::map<K, V, std::less<K>, std::allocator<std::pair<const K, V> > >& map);   // <long, CCharString> 0x00431493
    template <class T> void Transfer(T& value);              // <EClockHandType> 0x004E44AE
};

void CClockDef::Transfer(CPersistContext& context)
{
    context.TransferMap(Sound);
    context.Transfer(HandType);
}
''')
# CUIMiscThingsDef
P=lambda a:glob.glob(f'rebuild/src/compiled/*/*/*_{a}.cpp')[0]
SW1='#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_DTOR_SIZE_OWNER    // ~_Rb_tree copy as 0x004301F3\n'
for a in('004304e0','004317d0'):
    t=open(P(a)).read(); assert SW1 in t; open(I+f'src/{a}.cpp','w').write(t.replace(SW1,SW1+'#define FABLE_RETAIL_STLP_CHAR_LONG_ERASE_OWNER_PASS26    // _M_erase of map<CCharString, long> as 0x0043020A\n').rstrip('\n')+'\n')
sdd('004317b0',28,'NUISystem::CUIMiscThingsDef','01230eec','004304e0','00/43/NUISystemCUIMiscThingsDef_CUIMiscThingsDef_004304e0.cpp','the constructor',cls='CUIMiscThingsDef@NUISystem')
shutil.copy(S+'codex_review/kits/C_MAPCTOR_1/stage/rebuild/include/engine/CBlendedParticleEffectSet.h',I+'hdr/')   # only until C_MAPCTOR_1 has landed
for f in glob.glob(L+'r/dt9src/*.cpp'): shutil.copy(f,I+'src/')
for f in glob.glob(L+'r/dt9hdr/*.h'): shutil.copy(f,I+'hdr/')
R=sorted(x[:8] for x in os.listdir(I+'src')); open(I+'rows.txt','w').write('\n'.join(R)+'\n'); print(len(R))
