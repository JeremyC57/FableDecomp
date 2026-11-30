// CGameScriptInterface::SetHouseOwnedByPlayer -- update house ownership/rental state and hero property count
// Leaf: ?SetHouseOwnedByPlayer@CGameScriptInterface@@UBEXABVCScriptThing@@_N1@Z
// NF558 (2026-11-30, virtual class-move pilot; F557-6 / R520-2): the self was ?SetHouseOwnedByPlayer@CGameScriptInterfaceMethods@@QBEXABUScriptMethods@@_N1@Z
//   (a non-virtual member of a stand-in derived class over a stand-in script-thing class); it is the CGameScriptInterface virtual of slot 432
//   (engine/CGameScriptInterface.h, vtable 0x01260F0C; Ego_r / FableWin ?SetHouseOwnedByPlayer@CGameScriptInterface@@UBEXABVCScriptThing@@_N1@Z;
//   retail `ret 0Ch`, NF554-1). Defined on the engine class (FABLE_RETAIL_NSCRIPT) with the engine CScriptThing (slot 11 GetPThing +0x2C, its
//   only CScriptThing call); the CThing view, its component map and LowerBound 0x0040F020 stay HEAD's row-local model (F557-6 (b) does not apply).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
#define FABLE_RETAIL_CTCBUYABLEHOUSE_FLAT_SETRENTED_SETOWNED // NF292: SetRented 0x006C1150 / SetOwnedByPlayer 0x006C17B0 from CTCBuyableHouse.h (Ego_r + FableWin QAE). Retail00895ED0,289 bytes;0040F020 lower_bound,0099A2E0 base destructor,00BFE9BC delete; CTCAIScratchpad donor layout.
#define FABLE_RETAIL_NSCRIPT
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"
#include "fable_string.h"
#include "engine/CTCBuyableHouse.h"
#include "engine/C3DVector.h"
// agentNF17: the ComponentEntry / ComponentMap stand-ins are the explicit specialisation CVectorMap<ETCInterfaceType, CTCBase*> (the
//   landed 0x0074EE90 idiom) and its std::pair value_type; 0x0040F020 is its LowerBound (NF14 / established spelling).
class CTCBase;
enum ETCInterfaceType { };
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type *_M_start,*_M_finish,*_M_end_of_storage;                     // the STLport vector
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap;
typedef ComponentMap::value_type ComponentEntry;
struct CThingNative{void* VTable;unsigned char Base[0x1c];unsigned int UsingComponents[9];ComponentMap Components;unsigned char Rest[0x41];unsigned char DeletedFlags;}; //004C73D0,004C7E50

#include "engine/CPlayerManager.h"
#define CPlayer CPlayerPdb
#include "engine/CPlayer.h"
#undef CPlayer
#include "engine/CTCHeroStats.h"
class CThingPlayerCreature : public CThingNative { };
class CPlayer : public CPlayerPdb { public: CThingPlayerCreature* GetPControlledCreature() const; }; //00487DC0
// Donor stats counts +E8/+EC differ from native +E0/+E4. No other stats fields are accessed here.
struct HeroStatsRetail{unsigned char BeforeCounts[0xe0];long NumberOfShopsOwned,NumberOfHousesOwned;};
struct BuyableHouseMethods:CTCBuyableHouse{}; //006C17B0 SetOwnedByPlayer,006C1150 SetRented: the CTCBuyableHouse.h members (NF292; were declared on this stand-in)
// Real CThing component lookup; result is deliberately unspecified when HasTC is false, as in native.
template<int Key,class T> FABLE_FORCEINLINE T* GetComponent(CThingNative* thing){T* result;if(thing->UsingComponents[Key>>5]&(1u<<(Key&31))){ComponentMap* map=&thing->Components;ComponentEntry* it=map->LowerBound((ETCInterfaceType)Key);ComponentEntry* end=map->_M_finish;result=(T*)((it==end||it->first>Key?end:it)->second);}return result;}
void CGameScriptInterface::SetHouseOwnedByPlayer(const CScriptThing& script,bool owned,bool rented)const{
 CThingNative* thing=reinterpret_cast<CThingNative*>(script.GetPThing());if(thing&&!(thing->DeletedFlags&1)&&(thing->UsingComponents[6]&0x200000)){
 BuyableHouseMethods* house=GetComponent<213,BuyableHouseMethods>(thing);if(house){house->SetOwnedByPlayer(owned);house->SetRented(rented);
 CThingNative* hero=PlayerManager->GetMainPlayer().GetPControlledCreature();if(hero&&!(hero->DeletedFlags&1)&&(hero->UsingComponents[0]&0x10)){HeroStatsRetail* stats=GetComponent<4,HeroStatsRetail>(hero);if(thing->UsingComponents[2]&0x80000){if(owned)++stats->NumberOfShopsOwned;else --stats->NumberOfShopsOwned;}else{if(owned)++stats->NumberOfHousesOwned;else --stats->NumberOfHousesOwned;}}
 }}
}
