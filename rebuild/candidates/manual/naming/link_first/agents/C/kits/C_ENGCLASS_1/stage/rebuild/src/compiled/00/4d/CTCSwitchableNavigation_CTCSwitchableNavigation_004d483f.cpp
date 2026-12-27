// CTCSwitchableNavigation::CTCSwitchableNavigation(CThing& thing) -- CTCBase(thing), then this class's vtable and MapIndex = 0
// Leaf: ??0CTCSwitchableNavigation@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D483F, 28 bytes (size-optimised TU, odd entry), thiscall, `ret 4`. Vtable 0x0123C02C.
// Identity (proven): CTCSwitchableNavigation::CTCSwitchableNavigation(CThing&); evidence: it stores vtable 0x0123C02C whose RTTI is .?AVCTCSwitchableNavigation@@ (: CTCBase : CBaseClassNonCopyable : CBaseClass); FableWin.pdb holds
//   ??0CTCSwitchableNavigation@@QAE@AAVCThing@@@Z; its only caller is the type factory 0x004D877C.
// Label: the manifest's "CCrimeStatBar" is propagated (family H073: six TC constructors that zero one member, the shape of the landed
//   family G056, e.g. CTCCreatureHive::CTCCreatureHive 0x004D45C7).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800.
// Layout: Ego_r.pdb CTCSwitchableNavigation::MapIndex (long) at retail +0x0c.
// Model: engine/CTCSwitchableNavigation.h, FABLE_RETAIL_VT_CTCSWITCHABLENAVIGATION: the constructor is written in the class. In FableWin.pdb tc_register.obj has it
//   (function 1346) between Alloc, StatGetClassTypeName and GetInterfaceType, GetClassTypeName, the deleting destructor (1347 to 1350); tc_switchable_navigation.obj
//   has the destructor and no constructor. Fable.exe has the same order: 0x004D483F, 0x004D485B, 0x004D485F, 0x004D486F, and 0x007876D0 far away.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCSWITCHABLENAVIGATION
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCSwitchableNavigation.h"
namespace {
// Fidelity: scaffolding, not retail (never called): makes the unit write the constructor, the class table and its deleting destructor, compiled for size.
CTCSwitchableNavigation* MakeNavigation(CThing& thing) { return new CTCSwitchableNavigation(thing); }
}
