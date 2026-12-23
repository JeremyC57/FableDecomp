// CCreatureAction_ForcePushOutOf::CCreatureAction_ForcePushOutOf(CThingCreatureBase& thing) -- Initialise the combat action and its flag.
// Leaf: ??0CCreatureAction_ForcePushOutOf@@QAE@AAVCThingCreatureBase@@@Z
// Identity: own full RTTI 01286874 and original PDB constructor; base00858030 takes CThingCreatureBase&,long,const CSoundPair&.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define CCreatureAction_ForcePushOutOf CCreatureAction_ForcePushOutOf_HeaderLayout
#include "engine/CCreatureAction_ForcePushOutOf.h"
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
#undef CCreatureAction_ForcePushOutOf
// Layout: CCombatActionBase header is quarantined. Retail base is0x114 bytes; derived bool+0x114, consistent with donor0x12c after container correction. Opaque base data is not accessed here. The genuine polymorphic model is required for constructor vtable stores; the available derived header is flattened.
class CThingCreatureBase;
class CSoundPair {public:long FirstSound,LastSound;CSoundPair(long first=0,long last=0):FirstSound(first),LastSound(last){}};
class CCreatureAction_ForcePushOutOf:public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
public:bool OnlyHitEnemies;virtual ~CCreatureAction_ForcePushOutOf();CCreatureAction_ForcePushOutOf(CThingCreatureBase&);};
CCreatureAction_ForcePushOutOf::CCreatureAction_ForcePushOutOf(CThingCreatureBase& thing):CCombatActionBase(thing,150,CSoundPair()),OnlyHitEnemies(false){}