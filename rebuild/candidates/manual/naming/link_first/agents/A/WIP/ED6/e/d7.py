# 00488b20 / 004a0940 / 0048bc70 / 0048cc60: the holy-site search. std::for_each with CFillListIfPlayerStart, find_if with mem_fun(&CThing::IsSameScriptName)
import sys,glob,os,re; sys.path.insert(0,'.')
from hd import new,hd
S='w/06'; W=os.environ['W']
hd(S,'stlport/member_binders.h',('''template <class _Operation> 
class binder2nd
''','''#ifdef FABLE_RETAIL_STLP_CONST_MEM_FUN1_PTR
// Off by default (rows 0x00488B20, 0x004A0940, 0x0048CC60): the pointer form for a const member with one argument, STLport's own text.
// FableWin.pdb ??$mem_fun@_NVCThing@@VCCharString@@@std@@YI?AV?$const_mem_fun1_t@_NVCThing@@VCCharString@@@0@P8CThing@@BE_NVCCharString@@@Z@Z.
template <class _Ret, class _Tp, class _Arg>
class const_mem_fun1_t : public binary_function<const _Tp*,_Arg,_Ret> {
  typedef _Ret (_Tp::*__fun_type)(_Arg) const;
public:
  explicit const_mem_fun1_t(__fun_type __pf) : _M_f(__pf) {}
  _Ret operator()(const _Tp* __p, _Arg __x) const { return (__p->*_M_f)(__x); }
private:
  __fun_type _M_f;
};
template <class _Result, class _Tp, class _Arg>
inline const_mem_fun1_t<_Result,_Tp,_Arg>
mem_fun(_Result (_Tp::*__f)(_Arg) const) { return const_mem_fun1_t<_Result,_Tp,_Arg>(__f); }
#endif
template <class _Operation> 
class binder2nd
'''),base='head')
hd(S,'engine/CThing.h',('''    CPlayer& GetPlayer();                                        // 0x004C7A30
#ifdef FABLE_RETAIL_CTHING_STATEACCESS
''','''    CPlayer& GetPlayer();                                        // 0x004C7A30
#ifdef FABLE_RETAIL_CTHING_ISSAMESCRIPTNAME
    // Off by default (rows 0x0048BC70, 0x00488B20, 0x004A0940, 0x0048CC60): Ego_r.pdb 0x004961D0 / FableWin.pdb 0x01ACFBC0
    // ?IsSameScriptName@CThing@@QBE_NVCCharString@@@Z. Declaration only.
    bool IsSameScriptName(CCharString name) const;               // 0x0048BC70
#endif
#ifdef FABLE_RETAIL_CTHING_STATEACCESS
'''),base='head')
def src(a): return open(glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin1').read()
t=src('00488b20')
DEF='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISSAMESCRIPTNAME
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#define FABLE_RETAIL_STLP_CONST_MEM_FUN1_PTR
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGHOLYSITE_ISPLAYERSTART
'''
A=t.index('extern "C" void __cdecl free'); com=t[:A]
body='''#include "fable_string.h"
#include "engine/CClass.h"
#include "engine/CFillListIfPlayerStart.h"
#include "stlport/fable_algorithm.h"
#include "stlport/member_binders.h"
'''
P2='''extern CWideString GForceStartingHolySite;         // 0x013B866C (the character start holy site name)
struct CThingListOwner {
    unsigned char _pad00[0x8c];
    std::list<CClass*> HolySites;                  // +0x8c
};
class CThingManager { public:
    unsigned char    _pad00[4];
    CThingListOwner* Owner;                        // +0x04
};
'''
c=t[t.index('class CPlayer { public:'):]
c=c.replace('CRetailVector<CThing*> sites;','std::vector<CThingHolySite*> sites;')
c=c.replace('CopyHolySites(owner->HolySites.begin(), owner->HolySites.end(), back_inserter(sites));','const std::list<CClass*>& holySites = owner->HolySites;\n    std::for_each(holySites.begin(), holySites.end(), CFillListIfPlayerStart(sites));')
c=c.replace('CThing** found = std::find_if(sites.begin(), sites.end(), std::bind2nd(std::ptr_fun(&IsThingScriptNamed), ((CWideString*)&GForceStartingHolySite)->ToCharString()));','CThingHolySite** found = std::find_if(sites.begin(), sites.end(), std::bind2nd(std::mem_fun(&CThing::IsSameScriptName), GForceStartingHolySite.ToCharString()));')
c=c.replace('(const CThingHolySite*)*found','*found').replace('(const CThingHolySite*)best','best').replace('.MagSquared()','.GetSquaredMagnitude()').replace('CThing* best = 0','CThingHolySite* best = 0').replace('for (CThing** it','for (CThingHolySite** it').replace('CThing* thing = *it','CThingHolySite* thing = *it')
new(S,'00488b20',com+DEF+body+P2+c)
def head(a): t=src(a); return t[:re.search(r'(?m)^(?!//)',t).start()]
# 0048bc70
h=head('0048bc70'); D=[l for l in src('0048bc70').split('\n') if l.startswith('#define')]
new(S,'0048bc70','''// CThing::IsSameScriptName(CCharString name) const -- the find_if predicate of the holy-site searches: is the thing's script name this name?
// Leaf: ?IsSameScriptName@CThing@@QBE_NVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048BC70, 65 bytes, thiscall (the CCharString by value on the stack, destroyed by the
//   callee: ~CCharString 0x0099EAE0), `ret 4`. _stricmp 0x00BFEBA8 (the MSVCR71 import thunk) of the two texts (each from GetAsCharArray: NullChar 0x0129AAF4 for a null string);
//   the script name is CThing::ScriptName +0x74 (GetScriptName, inline).
// Name: Ego_r.pdb 0x004961D0 and FableWin.pdb 0x01ACFBC0, in both next to ??RCFillListIfPlayerStart / the _Find_if over CThingHolySite* whose predicate is
//   binder2nd<const_mem_fun1_t<bool, CThing, CCharString> >. CPlayer::LocateCharacterStartHolySite 0x00488B20 and CWorld::TeleportHeroToHSP 0x004A0940 bind it with
//   mem_fun; 0x0048CC60 is that find_if instance. Was IsThingScriptNamed, a free `__fastcall` function (descriptive).
'''+'\n'.join(D)+'''
#define FABLE_RETAIL_CTHING_ISSAMESCRIPTNAME
#include "engine/CThing.h"
extern "C" int __cdecl _stricmp(const char* a, const char* b);   // 0x00BFEBA8, the MSVCR71.DLL import thunk

bool CThing::IsSameScriptName(CCharString name) const
{
    return _stricmp(GetScriptName().GetAsCharArray(), name.GetAsCharArray()) == 0;
}
''')
# 0048cc60
FD='\n'.join(l for l in DEF.split('\n') if l and 'FOR_EACH' not in l and 'SPRINTF' not in l and 'OVERFLOW' not in l and 'ISPLAYERSTART' not in l)+'\n'
FI='std::binder2nd<std::const_mem_fun1_t<bool, CThing, CCharString> >'
new(S,'0048cc60','''// std::__find_if<CThingHolySite**, binder2nd<const_mem_fun1_t<bool, CThing, CCharString> > >(CThingHolySite** first, CThingHolySite** last, binder2nd pred, const random_access_iterator_tag&) -- STLport four-way unrolled random-access search
// Leaf: ??$__find_if@PAPAVCThingHolySite@@V?$binder2nd@V?$const_mem_fun1_t@_NVCThing@@VCCharString@@@std@@@std@@@std@@YIPAPAVCThingHolySite@@PAPAV1@0V?$binder2nd@V?$const_mem_fun1_t@_NVCThing@@VCCharString@@@std@@@0@ABUrandom_access_iterator_tag@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048CC60, 490 bytes, /Gr `__fastcall` (first ecx, last edx), `ret 0Ch` (the 8-byte binder by value + the tag
//   reference). Callers: CPlayer::LocateCharacterStartHolySite 0x00488B20, CWorld::TeleportHeroToHSP 0x004A0940 and 0x0048D037 (the find_if wrapper).
// Name: STLport's own function; the template arguments are those of ??$_Find_if@ in Ego_r.pdb (0x00496310) and FableWin.pdb (0x01AD9BF0), the same search in
//   the library of those builds. Was spelled over CThing** and pointer_to_binary_function<CThing*, CCharString, bool>.
// Callees: CCharString copy constructor 0x0099EC30, ~CCharString 0x0099EAE0; CThing::IsSameScriptName 0x0048BC70 through the binder's member pointer.
// Shape: stlport/fable_algorithm.h and stlport/member_binders.h, STLport's own text. The element is loaded (`mov ebx,[esi]`) before the bound name is copied:
//   the CThingHolySite* is converted to the binder's const CThing* argument first.
'''+FD+'''#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingHolySite.h"
#include "stlport/fable_algorithm.h"
#include "stlport/member_binders.h"
template CThingHolySite** __fastcall std::__find_if<CThingHolySite**, %s >(CThingHolySite**, CThingHolySite**,
    %s, const std::random_access_iterator_tag&);
'''%(FI,FI))
# 004a0940
t=src('004a0940'); A=t.index('extern "C" void __cdecl free'); com=t[:A]
i=t.index('#include "engine/CBaseClass.h"'); j=t.index('class CThing {'); k=t.index('class CPlayer {'); l=t.index('template <class T>\nstruct CRetailVector'); m=t.index('class CWorld {'); 
mid=t[i:j]; pl=t[k:l]; w=t[m:]
w=w.replace('CRetailVector<CThing*> sites;','std::vector<CThingHolySite*> sites;').replace('CopyHolySites(owner->HolySites.begin(), owner->HolySites.end(), back_inserter(sites));','const std::list<CClass*>& holySites = owner->HolySites;\n    std::for_each(holySites.begin(), holySites.end(), CFillListIfPlayerStart(sites));')
w=w.replace('CThing** found = std::find_if(sites.begin(), sites.end(), std::bind2nd(std::ptr_fun(&IsThingScriptNamed), name));','CThingHolySite** found = std::find_if(sites.begin(), sites.end(), std::bind2nd(std::mem_fun(&CThing::IsSameScriptName), name));')
D4=DEF.replace('#define FABLE_RETAIL_CCHARSTRING_SPRINTF\n','').replace('#define FABLE_RETAIL_CWIDESTRING\n','')
new(S,'004a0940',com+D4+'#define FABLE_RETAIL_CTHING_STATEACCESS\n#define FABLE_RETAIL_NSCRIPT\n'+"""#include "fable_string.h"
#include "engine/CClass.h"
#include "engine/CThingHolySite.h"
#include "stlport/fable_algorithm.h"
#include "stlport/member_binders.h"
namespace {                                             // the shared class text; what it includes is included above
#include "engine/CFillListIfPlayerStart.h"
}
#include "engine/CCountedPointer.h"
"""+mid.replace('#define FABLE_RETAIL_NSCRIPT\n','')+pl.replace('#define FABLE_RETAIL_NSCRIPT\n','')+P2[P2.index('struct CThingListOwner'):]+'\n'+w)
