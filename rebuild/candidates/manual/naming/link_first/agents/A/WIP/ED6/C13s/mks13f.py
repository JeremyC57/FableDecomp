# sources of C_USED_13 (17 rows), run only after restore.sh
import os,re; CB=['CAISTATEGROUP_TESTTESTTEST_PASS27']
W=os.environ['W']+'/'; P={x[-12:-4]:x for x in open('w/J/cpps.txt').read().split()}; OUT='w/T13/f13/'; os.makedirs(OUT,exist_ok=True); M={}
src=lambda a: open(W+P[a],encoding='latin1',newline='').read().replace('\r\n','\n')
def put(n,s,m): open(OUT+n+'.cpp','w',encoding='latin1',newline='').write(s.rstrip()+'\n'); M[n]=m
def one(s,a,b,c=1):
    assert s.count(a)==c,(s.count(a),a[:90]); return s.replace(a,b)
def thin(r,h,why,m):
    l=src(r).split('\n'); d=l[0]; f=next(x for x in l if x.startswith('// Leaf: ')); assert d.startswith('// ')
    put(r,d+'\n'+f+'\n// Option S thin row (owner ruling 2026-11-24) of 0x%s: %s\n//   The unit is included below with no code of its own, and compiled with that unit\'s catalog flags (none).\n#include "../%s"\n'%(h.upper(),why,P[h].split('rebuild/',1)[1]),m)
# 1 the experience screen
s=src('0056f03d'); d=s.split('\n')[0]; s=s[:s.index('#pragma optimize("s", on)')]
s=one(s,'''// Retail offsets: the PDB header has these at +0x224/+0x234/+0x244/+0x254 (16-byte vectors there,
// 12-byte STLport vectors in retail), so a local retail-offset model is used.
''','''// Unit: the three callers 0x0056F497, 0x0056F4A1 and 0x0056F4B0 are thin rows of this file. FableWin.pdb has all four in tc_inventory_experience.obj.
//   Each hands `this` to the base function without reloading ecx: the compiler has seen that the function above them leaves it alone.
''')
if 'Leaf:' not in s: s=s.replace(d+'\n',d+'\n// Leaf: ?ResetExperienceSpendValues@CTCInventoryExperience@@QAEXXZ\n',1)
D='CTCINVENTORYEXPERIENCE VT_CTCINVENTORYEXPERIENCE CTCINVENTORYEXPERIENCE_MENULIST CTCINVENTORYEXPERIENCE_SPENDINFO CTCINVENTORYEXPERIENCE_SPENDVALUES CTCINVENTORYEXPERIENCE_STATINDICATOR_DECL CENGINEPERSISTENTPRIMITIVEBASE CCHARSTRING CWIDESTRING CTCBASE CTCINVENTORYBASE DEF_CLASS_BASE CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22'.split()
s+=''.join('#define FABLE_RETAIL_%s\n'%x for x in D)+'''#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryExperience.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

void CTCInventoryExperience::ResetExperienceSpendValues()
{
    long i;
    for (i = 0; i < 4; ++i)
        ExperienceSpendValuesPool[i].currentSpend = ExperienceSpendValuesPool[i].initialSpend;
    for (i = 0; i < 10; ++i)
        ExperienceSpendValuesStats[i].currentSpend = ExperienceSpendValuesStats[i].initialSpend;
    for (i = 1; i < 20; ++i)
        ExperienceSpendValuesAbility[i].currentSpend = ExperienceSpendValuesAbility[i].initialSpend;
    ExperienceSpendMagnitude = 0;
}
'''+''.join('\nvoid CTCInventoryExperience::%s()\n{\n    ResetExperienceSpendValues();\n    CTCInventoryBase::%s();\n}\n'%(f,f) for f in('ProcessInventoryInputLeft','ProcessInventoryInputRight','ProcessButtonYReleased'))
put('0056f03d',s,'the class of engine/CTCInventoryExperience.h in place of a local one; the unit holds its three callers 0x0056F497, 0x0056F4A1 and 0x0056F4B0 too')
for r in('0056f497','0056f4a1','0056f4b0'): thin(r,'0056f03d','FableWin.pdb has both functions in tc_inventory_experience.obj, and retail\'s code shows that the compiler had seen 0x0056F03D when it wrote this one.\n//   The row had a copy of that function before, unrolled by the speed mode, strong against the real one.','thin row of 0x0056F03D, its own copy of that function is gone')
# 2 CTCNoise
s=src('00749810'); s=one(s,'#define FABLE_RETAIL_HEARING\n','#define FABLE_RETAIL_HEARING\n#define FABLE_RETAIL_CTCNOISE_IMPLICIT_DTOR\n'); s=one(s,'#define FABLE_RETAIL_CTCNOISEDEF_IMPLICIT_DTOR\n','''// Unit: the destructor 0x00749A70 is a thin row of this file. FableWin.pdb has both in tc_noise.obj: the constructor with its line (tc_noise.cpp 15), the
//   destructor without any, so the compiler wrote it. The class does not declare it here (FABLE_RETAIL_CTCNOISE_IMPLICIT_DTOR).
#define FABLE_RETAIL_CTCNOISEDEF_IMPLICIT_DTOR
'''); put('00749810',s,'the destructor is the compiler\'s (new switch of engine/CTCNoise.h); the unit holds 0x00749A70 too')
thin('00749a70','00749810','the unit of the constructor of CTCNoise. FableWin.pdb has both in tc_noise.obj: the constructor with its line (tc_noise.cpp 15), the destructor without any.\n//   The row had local classes and a second constructor of its own before, strong against the real one.','thin row of 0x00749810, the local classes and the second constructor are gone')
# 3 the dragon
g=src('00d259a0'); h=src('00d258c0'); i=g.index('void NScript::CQ_DragonBossFightScript::SetDragonState'); j=g.index('void NScript::CQ_DragonBossFightScript::CDragon::OnPredicateFail')
b=h[h.index('void CQ_DragonBossFightScript::SetDragonState(EDragonState state)\n{'):].rstrip(); b=b[:b.rindex('}')].rstrip()+'\n'
for x,y in (('DRAGON_HIGH_HEALTH','DS_HEALTH_HIGH'),('DRAGON_MEDIUM_HEALTH','DS_HEALTH_MEDIUM'),('DRAGON_VERY_LOW_HEALTH','DS_HEALTH_VERY_LOW'),('DRAGON_LOW_HEALTH','DS_HEALTH_LOW')): b=b.replace(x,y)
b=one(b,'(state == DS','(DragonState == DS',4).replace('void CQ_Dragon','void NScript::CQ_Dragon')
hd=h[:h.index('#define FABLE_RETAIL_CDEFSTRINGTABLE')].rstrip()+'''
//   The chain tests the member, not the argument: FableWin.exe compares [this+6Ch] four times. With the argument 0x00D259A0 comes out with another register.
// Unit: 0x00D259A0 CDragon::OnPredicateFail is a thin row of this file. FableWin.pdb has both in register_scripts.obj (q_dragonbossfight.hpp 204 to 230
//   and 376 to 381), and retail's code there has this function expanded for DS_DEAD, where only the store is left.
'''
put('00d258c0',hd+g[g.index('#define'):i]+'\n'+b+'\n'+g[j:],'the class of engine/CQ_DragonBossFightScript.h in place of a local one, the state tests read the member as in FableWin.exe; the unit holds 0x00D259A0 too')
thin('00d259a0','00d258c0','FableWin.pdb has both functions in register_scripts.obj (q_dragonbossfight.hpp 204 to 230 and 376 to 381).\n//   The row had SetDragonState as a switch with a jump table of its own before, strong against the real one.','thin row of 0x00D258C0, its own copy of SetDragonState is gone')
# 4 the wizard battle: 0x00E1DA40 is the unit, its class has the virtual functions that engine/CQ_WizardBattleScript.h does not declare
s=src('00e1da40'); s=one(s,'inline CScriptThing::~CScriptThing() {}','inline CScriptThing::CScriptThing() : CBaseClass(), PImp() { }\ninline CScriptThing::~CScriptThing() {}')
i=s.index('#include "engine/CScriptBase.h"\n'); j=s.index('namespace NScript {\nclass CQ_SunnyvaleMasterData;'); s=s[:i]+'#define FABLE_RETAIL_CLEVELSCRIPTBASE\n#include "engine/CLevelScriptBase.h"\n'+s[j:]
i=s.index('// Layout: engine/CLevelScriptBase.h declares'); j=s.index('// Callees: ~CScriptThing inline'); s=s[:i]+'''// Class: the base is engine/CLevelScriptBase.h's with the compiler's own destructor. CQ_WizardBattleScript stays local: engine/CQ_WizardBattleScript.h does not
//   declare its three virtual functions, and this file writes the class table.
'''+s[j:]
k=s.index('// TU: the PDB ctor is defined'); e=s.index('\n',k)+1; s=s[:k]+'''// Unit: the constructor 0x00E1A800 is a thin row of this file. FableWin.pdb has both in register_scripts.obj: the constructor with its line
//   (q_wizardbattle.hpp 17), the destructor without any, so the compiler wrote it.
'''+s[e:]; put('00e1da40',s,'the base of engine/CLevelScriptBase.h in place of a local one; the constructor expands those of its three CScriptThing members, equal to 0x00E1A800')
thin('00e1a800','00e1da40','FableWin.pdb has both functions in register_scripts.obj: the constructor with its line (q_wizardbattle.hpp 17), the destructor without any.\n//   There the constructor is equal to retail with all call targets. The row had a stand-in base and local containers before.','thin row of 0x00E1DA40, the stand-in base and the unused local containers are gone')
# 5 CScriptDef
thin('00f29530','00f2a250','FableWin.pdb has the constructor, the assignment and this destructor in register_defs.obj, and gives the destructor no source lines.\n//   The row had an empty constructor of its own before, which called the base constructor where retail expands it, strong against the real one.','thin row of 0x00F2A250, whose file does not change; its own constructor is gone')
s=src('00f2d6e0'); s=one(s,'#define FABLE_RETAIL_DEF_CLASS_BASE\n','#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS   // with the next one the constructor below equals retail\'s 0x00F28F90\n#define FABLE_RETAIL_CVECTORMAP_CTOR\n')
s=one(s,'''// Emission trigger (the device of the landed destructor row 0x00F29530): the constructor needs the vtable, the vtable needs the
// inline virtual above. Retail's own constructor 0x00F28F90 (landed) lives in the same translation unit.
''','''// Emission trigger: the constructor needs the vtable, the vtable needs the inline virtual above. Retail's own constructor 0x00F28F90 (landed) lives in the
// same translation unit, and this one is equal to it.
'''); put('00f2d6e0',s,'two switches more, and its constructor is equal to 0x00F28F90')
# 6 the expression list
s=src('005f4c8f'); s=re.sub(r'#pragma auto_inline\((off|on)\)[^\n]*\n','',s); print([l for l in s.split('\n') if 'console category builder' in l or 'never stored' in l or 'Only GetExp' in l or '005f3f7b' in l.lower()])
s=s.replace('''// The console category builder 0x005F3F7B, defined just above this function in retail's TU (its landed row is
// CTCInventoryAbilities_ConstructExpressionCategoryList_005f3f7b.cpp); VC7.1 reads its body and sees that the references it gets
// are never stored. Only GetExpressionsListUIComponent is graded here.
''','''// The console category builder 0x005F3F7B stands above this function in the original too, and its copy here is equal to it. FableWin.pdb has both in tc_inventory_abilities.obj (tc_inventory_abilities.cpp
// 2292 to 2400 and 1978 to 2078). VC7.1 reads its body and sees that the references it gets are never stored.
'''); assert 'its copy here is equal' in s; s=one(s,'#define FABLE_RETAIL_CDELETION\n','#define FABLE_RETAIL_CDELETION\n#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // the copy of LowerBound equals 0x0040F020\n'); put('005f4c8f',s,'the pragma that kept the member\'s destructor out of line is gone; its copies of ConstructExpressionCategoryList and LowerBound are equal to 0x005F3F7B and 0x0040F020')
# 7 the two searches
DS='CTHINGSEARCHTOOLS STLP_VECTOR_OVERFLOW_OUTOFLINE CTHINGSEARCHTOOLS_CLIPAREA CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA CTHINGSEARCHTOOLS_ROUGHAREA_THISEND CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL CTCMAPWHO CTCMAPWHO_SEARCHID CTHINGPHYSICAL CTHINGGAMEOBJECT CINTELLIGENTPOINTER CTHING CTCBASE CTHING_STATTYPEFLAGS'.split()
for a,f1,f2,extra,inc in (('0075bc40','CThingFilter_IsNot','CThingFilter_CanCollideWithThing',['RIGIDBODY_CHECK_COLLISIONS_PASS29'],'#include "engine/CThingFilter_IsNot.h"\n#include "engine/CThingFilter_CanCollideWithThing.h"\n'),
    ('00971530','CThingFilter_CanBeUsedAsCover','CThingFilter_MakesLineWithPosInDirectionOfLine',CB,'#include "engine/CThingFilter_CanBeUsedAsCover.h"\n#include "engine/C3DVector.h"\n// No shared header has this class.\nclass CThingFilter_MakesLineWithPosInDirectionOfLine {\npublic:\n    bool operator()(const CThing&) const;                          // 0x006A7AD0\n    C3DVector Pos;                                                 // +0x00\n    C3DVector Line;                                                // +0x0c\n};\n')):
    s=src(a); L=s.split('\n'); H=[]
    for l in L:
        if not l.startswith('//'): break
        H.append(l)
    h='\n'.join(H)+'\n'; x=h.index('// Plan phase 3'); e=h.index('\n',x)+1; h=h[:x]+h[e:]; x=h.index('// Layout: CThingSearchTools as engine/'); h=h[:x]+'''// Source: the instance of the template in engine/CThingSearchTools.h, with the switches of its twins 0x0095DB90 and 0x009793D0. The row had a model of its own of
//   the whole search before, with a vector whose growth function was strong; that function is pick-any now and equal to 0x00436AC0.
'''
    put(a,h+''.join('#define FABLE_RETAIL_%s\n'%x for x in DS+extra)+'''#include <stddef.h>
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CFilter_Bind2.h"
'''+inc+'''#include "stlport/fable_containers.h"
template void CThingSearchTools::GetAllThingsInRoughArea<CThing,std::vector<CThing*>,CFilter_Bind2<%s,%s> >(
    const C2DBoxI&,const CFilter_Bind2<%s,%s>&,std::vector<CThing*>&) const;
'''%(f1,f2,f1,f2),'the template of engine/CThingSearchTools.h in place of a model of its own; the growth function 0x00436AC0 is pick-any and equal')
# 7b the binary loader: its copy of the growth function with the statements of STLport
s=src('00521240'); assert s.count('#include "fable_compiler.h"\n')==1; s=s.replace('#include "fable_compiler.h"\n','#include "fable_compiler.h"\n#include "rebuild_abi.h"\n'); a=s.index('// Same-TU body of 0x00436AC0'); b=s.index('#pragma auto_inline(on)\n',a)
s=s[:a]+'''// The statements of STLport 4.6 (stl/_vector.h _M_insert_overflow for a trivial copy, _algobase.h max, fill_n and __copy_trivial), so that this copy is equal to
// 0x00436AC0. The row needs the body in sight.
template <class _Tp> inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }
template <class _Iter, class _Size, class _Tp> inline _Iter fill_n(_Iter __first, _Size __n, const _Tp& __x)
{
    for (; __n > 0; --__n, ++__first)
        *__first = __x;
    return __first;
}
inline void* FABLE_FASTCALL __copy_trivial(const void* __first, const void* __last, void* __result)   // 0x00405BA0
{
    return __last == __first ? __result
        : (char*)memmove(__result, __first, (const char*)__last - (const char*)__first) + ((const char*)__last - (const char*)__first);
}
#pragma auto_inline(off)
template <class _Tp, class _Alloc>
__declspec(noinline) void vector<_Tp, _Alloc>::_M_insert_overflow(_Tp* __position, const _Tp& __x, const __true_type&,
                                                                  unsigned int __fill_len, bool __atend)
{
    const unsigned int __old_size = size();
    const unsigned int __len = __old_size + (max)(__old_size, __fill_len);
    _Tp* __new_start = __len != 0 ? (_Tp*)malloc(__len * sizeof(_Tp)) : 0;
    _Tp* __new_finish = (_Tp*)__copy_trivial(this->_M_start, __position, __new_start);
    __new_finish = fill_n(__new_finish, __fill_len, __x);
    if (!__atend)
        __new_finish = (_Tp*)__copy_trivial(__position, this->_M_finish, __new_finish);
    if (this->_M_start)
        free(this->_M_start);
    this->_M_start = __new_start;
    this->_M_finish = __new_finish;
    this->_M_end_of_storage._M_data = __new_start + __len;
}
'''+s[b:]; put('00521240',s,'its copy of the growth function 0x00436AC0 has the statements of STLport and is equal; it differed, with the same work, and the row uses it')
# 8 the colour
s=src('009945e0'); i=s.index('class CRGBColour {'); print(s[s.index('// Shape'):i])
k=s.index('// through an inline predicate'); e=s.index('#define FABLE_RETAIL_CDATAINPUTSTREAM')
s=s[:k]+'''// through an inline predicate, chunk memcpy, `+=` bookkeeping). The colour is read into four zeroed bytes and the result built from them, red, green,
// blue, alpha (stores +2, +1, +0, +3): FableWin.exe writes the four zeros itself, without a constructor, and calls ??0CRGBColour@@QAE@EEEE@Z for the result.
'''+s[e:i]+'''#include "engine/CRGBColour.h"

CRGBColour CDataInputStream::ReadColour()
{
    unsigned char colour[4] = { 0, 0, 0, 0 };     // blue, green, red, alpha
    Read(colour, 4);
    return CRGBColour(colour[2], colour[1], colour[0], colour[3]);
}
'''; put('009945e0',s,'the class of engine/CRGBColour.h in place of a local one whose default constructor set the colour to 0; written as FableWin.exe shows it')
open('w/T13/M13.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(M.items()))); print(len(M))
