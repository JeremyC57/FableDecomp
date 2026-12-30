// std::_Construct(CCountedPointer<CCombatActionBase::CStrikeEvent>* p, const CCountedPointer<CCombatActionBase::CStrikeEvent>& value) -- STLport 4.6: placement new of a copy
// Leaf: ??$_Construct@V?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@V1@@std@@YIXPAV?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062F6D0, `__fastcall`.
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CTORS_PASS22
#define FABLE_RETAIL_STLP_LIST_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "engine/CThingCreatureBase.h"
#include "engine/CMeleeCombatAbilityDef.h"
#include "engine/CCombatActionBase.h"
typedef CCountedPointer<CCombatActionBase::CStrikeEvent> Value;
template void FABLE_FASTCALL std::_Construct(Value*, const Value&);
