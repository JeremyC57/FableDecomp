// CCreatureAction_SummonerFlameSlice::CCreatureAction_SummonerFlameSlice(const CCreatureAction_SummonerFlameSlice&) -- copy of the base CCombatActionBase and of the pointer PObstruction
// Leaf: ??0CCreatureAction_SummonerFlameSlice@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F89F0, 67 bytes, thiscall, `ret 4`, returns this. One caller: Clone 0x006F89C0, at 0x006F89D7.
// Callees: CCombatActionBase copy constructor 0x0062F3B0; CBaseIntelligentPointer 0x00A01B10, GetPItem 0x00A01B50 and SetPItem 0x00A01B90 (the inline CIntelligentPointer<CThing> copy constructor).
// Name: FableWin.pdb and Ego_d.pdb. Class table 0x01264214, 81 slots.
// Form: the implicit copy constructor of the shared class: the class records of Ego_r.pdb, FableWin.pdb and Ego_d.pdb mark it as compiler-generated.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_PROTOTYPE
#define FABLE_RETAIL_VT_CCREATUREACTION_SUMMONERFLAMESLICE
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_FINISHACTION
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_CTOR_DECLARED
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_SummonerFlameSlice.h"
// scaffolding, not retail: this instantiation only makes the compiler emit the implicit constructor
template void std::_Construct<CCreatureAction_SummonerFlameSlice, CCreatureAction_SummonerFlameSlice>(CCreatureAction_SummonerFlameSlice*, const CCreatureAction_SummonerFlameSlice&);
