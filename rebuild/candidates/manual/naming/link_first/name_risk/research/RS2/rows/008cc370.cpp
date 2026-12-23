// CCreatureAction_SheatheWeapons::CCreatureAction_SheatheWeapons(CThingCreatureBase& thing) -- Initialise the combat action and its flag.
// Leaf: ??0CCreatureAction_SheatheWeapons@@QAE@AAVCThingCreatureBase@@@Z
// Identity: own full RTTI 01282cec and original PDB constructor; base00858030 takes CThingCreatureBase&,long,const CSoundPair&.
// Layout: CCombatActionBase header is quarantined. Retail base is0x114 bytes; derived bool+0x114, consistent with donor0x12c after container correction. Opaque base data is not accessed here. The genuine polymorphic model is required for constructor vtable stores; the available derived header is flattened.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase;
class CSoundPair {public:long FirstSound,LastSound;CSoundPair(long first=0,long last=0):FirstSound(first),LastSound(last){}};
class CCreatureAction_SheatheWeapons:public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
public:bool PlayedSound;virtual ~CCreatureAction_SheatheWeapons();CCreatureAction_SheatheWeapons(CThingCreatureBase&);};
CCreatureAction_SheatheWeapons::CCreatureAction_SheatheWeapons(CThingCreatureBase& thing):CCombatActionBase(thing,0,CSoundPair()),PlayedSound(false){}