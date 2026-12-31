// std::__find_if<CThingHolySite**, binder2nd<const_mem_fun1_t<bool, CThing, CCharString> > >(CThingHolySite** first, CThingHolySite** last, binder2nd pred, const random_access_iterator_tag&) -- STLport four-way unrolled random-access search
// Leaf: ??$__find_if@PAPAVCThingHolySite@@V?$binder2nd@V?$const_mem_fun1_t@_NVCThing@@VCCharString@@@std@@@std@@@std@@YIPAPAVCThingHolySite@@PAPAV1@0V?$binder2nd@V?$const_mem_fun1_t@_NVCThing@@VCCharString@@@std@@@0@ABUrandom_access_iterator_tag@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048CC60, 490 bytes, /Gr `__fastcall` (first ecx, last edx), `ret 0Ch` (the 8-byte binder by value + the tag
//   reference). Callers: CPlayer::LocateCharacterStartHolySite 0x00488B20, CWorld::TeleportHeroToHSP 0x004A0940 and 0x0048D037 (the find_if wrapper).
// Name: STLport's own function; the template arguments are those of ??$_Find_if@ in Ego_r.pdb (0x00496310) and FableWin.pdb (0x01AD9BF0), the same search in
//   the library of those builds. Was spelled over CThing** and pointer_to_binary_function<CThing*, CCharString, bool>.
// Callees: CCharString copy constructor 0x0099EC30, ~CCharString 0x0099EAE0; CThing::IsSameScriptName 0x0048BC70 through the binder's member pointer.
// Shape: stlport/fable_algorithm.h and stlport/member_binders.h, STLport's own text. The element is loaded (`mov ebx,[esi]`) before the bound name is copied:
//   the CThingHolySite* is converted to the binder's const CThing* argument first.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISSAMESCRIPTNAME
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#define FABLE_RETAIL_STLP_CONST_MEM_FUN1_PTR
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingHolySite.h"
#include "stlport/fable_algorithm.h"
#include "stlport/member_binders.h"
template CThingHolySite** __fastcall std::__find_if<CThingHolySite**, std::binder2nd<std::const_mem_fun1_t<bool, CThing, CCharString> > >(CThingHolySite**, CThingHolySite**,
    std::binder2nd<std::const_mem_fun1_t<bool, CThing, CCharString> >, const std::random_access_iterator_tag&);
