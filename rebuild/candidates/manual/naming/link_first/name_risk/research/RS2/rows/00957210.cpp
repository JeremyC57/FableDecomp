// CCreatureAction_BriarRoseIntoInvulnerable::CCreatureAction_BriarRoseIntoInvulnerable(CThingCreatureBase& creature,CThingCreatureBase& enemy) -- initialise a two-hundred-fifty-frame combat action and track its enemy.
// Leaf: ??0CCreatureAction_BriarRoseIntoInvulnerable@@QAE@AAVCThingCreatureBase@@0@Z
// Identity: proven; own RTTI 01294B8C and both PDB two-creature-reference constructor; base00858030(Creature&,long,constCSoundPair&), PEnemy donor300->retail276, actual tracked-pointer ctor00A01B10/SetPItem00A01B90 and vtable0123E7D8.
// Layout: generated headers flatten real CBaseClass/CBaseObject/action inheritance and tracked-pointer API; exact original base chain and combat276/PEnemy8 view retained. CThing tags supply reference and pointer conversions only, no fields or object size used. No shared CSoundPair header.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CBaseObjectPointer;class CThing:public CBaseObject{};class CThingCreatureBase:public CThing{};
class CSoundPair{public:long FirstSound,LastSound;CSoundPair():FirstSound(0),LastSound(0){}};class CBaseIntelligentPointer{public:CBaseIntelligentPointer();virtual ~CBaseIntelligentPointer();CBaseObjectPointer* PData;void SetPItem(CBaseObject*);};template<class T>class CIntelligentPointer:public CBaseIntelligentPointer{public:CIntelligentPointer(T* p):CBaseIntelligentPointer(){SetPItem(p);}};
class CCreatureAction_BriarRoseIntoInvulnerable:public CCombatActionBase{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual bool IsToFaceTargetAtStart() const;
public:CIntelligentPointer<CThingCreatureBase> PEnemy;CCreatureAction_BriarRoseIntoInvulnerable(CThingCreatureBase&,CThingCreatureBase&);};
CCreatureAction_BriarRoseIntoInvulnerable::CCreatureAction_BriarRoseIntoInvulnerable(CThingCreatureBase& creature,CThingCreatureBase& enemy):CCombatActionBase(creature,250,CSoundPair()),PEnemy(&enemy){}