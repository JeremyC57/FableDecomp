// CCreatureAction_StopEatingAtTable::Clone() const -- copy the action through its original base and concrete type.
// Leaf: ?Clone@CCreatureAction_StopEatingAtTable@@UBEPAVCCreatureActionBase@@XZ
// Identity: proven; own RTTI vtable slot11 Clone plus exact PDB const API returning CCreatureActionBase*; first copied vtable is CCreatureAction_PutDownThingAtTable; field Mode at0xa8 from own transfer and PDB original; genuine implicit copy through CCreatureActionBase helper0062EBC0.
// Layout: generated headers flatten virtual base inheritance and omit copy/Clone APIs. Real original CBaseClass/CBaseObject/CCreatureActionBase/CCombatActionBase chain retained; base168/combat276, exact allocation0xac. The intermediate class member is original enum/bool, copied implicitly.
#define FABLE_TEST_CREATURE_ACTION_LIFETIME
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#ifdef _MSC_VER
void* __cdecl operator new(unsigned int);
#else
#include <stddef.h>
#endif
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CThingAICreature.h"
#include "engine/CCreatureAction_Tankard.h"
class CCreatureActionBase;
class CBaseObjectPointer;class CCombatActionBase:public CCreatureActionBase{public:unsigned char CombatState[0x114-0xa8];CCombatActionBase();CCombatActionBase(const CCombatActionBase&);};
enum EUnsheatheWeaponType{UNSHEATHE_DEFAULT=0,UNSHEATHE_TEST=17};namespace NCreatureMode{}
class CCreatureAction_StopEatingAtTable:public CCreatureAction_PutDownThingAtTable{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
public:};
CCreatureActionBase* CCreatureAction_StopEatingAtTable::Clone()const{return new CCreatureAction_StopEatingAtTable(*this);}