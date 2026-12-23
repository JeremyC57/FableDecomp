// CCreatureAction_BriarRoseIntoInvulnerable::CCreatureAction_BriarRoseIntoInvulnerable(CThingCreatureBase& creature,CThingCreatureBase& enemy) -- initialise a two-hundred-fifty-frame combat action and track its enemy.
// Leaf: ??0CCreatureAction_BriarRoseIntoInvulnerable@@QAE@AAVCThingCreatureBase@@0@Z
// Identity: proven; own RTTI 01294B8C and both PDB two-creature-reference constructor; base00858030(Creature&,long,constCSoundPair&), PEnemy donor300->retail276, actual tracked-pointer ctor00A01B10/SetPItem00A01B90 and vtable0123E7D8.
// Layout: generated headers flatten real CBaseClass/CBaseObject/action inheritance and tracked-pointer API; exact original base chain and combat276/PEnemy8 view retained. CThing tags supply reference and pointer conversions only, no fields or object size used. No shared CSoundPair header.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // its deleting destructor in the size form of 0x004D6915
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
class CCreatureAction_BriarRoseIntoInvulnerable:public CCombatActionBase{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual bool IsToFaceTargetAtStart() const;
public:CIntelligentPointer<CThingCreatureBase> PEnemy;CCreatureAction_BriarRoseIntoInvulnerable(CThingCreatureBase&,CThingCreatureBase&);};
CCreatureAction_BriarRoseIntoInvulnerable::CCreatureAction_BriarRoseIntoInvulnerable(CThingCreatureBase& creature,CThingCreatureBase& enemy):CCombatActionBase(creature,250,CSoundPair()),PEnemy(&enemy){}
