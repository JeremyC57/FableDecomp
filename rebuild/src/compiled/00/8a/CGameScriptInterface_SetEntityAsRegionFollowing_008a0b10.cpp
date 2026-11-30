// CGameScriptInterface::SetEntityAsRegionFollowing(const CScriptThing&,const CScriptThing&,bool) -- add or remove a live follower
// Leaf: ?SetEntityAsRegionFollowing@CGameScriptInterface@@UBEXABVCScriptThing@@0_N@Z
// NF558 (2026-11-30, virtual class-move pilot; F557-6 / R520-2): the self was ?SetEntityAsRegionFollowing@CGameScriptInterfaceMethods@@QBEXABUScriptMethods@@0_N@Z
//   (a non-virtual member of a stand-in derived class over a stand-in script-thing class); it is the CGameScriptInterface virtual of slot 480
//   (engine/CGameScriptInterface.h, vtable 0x01260F0C; Ego_r / FableWin ?SetEntityAsRegionFollowing@CGameScriptInterface@@UBEXABVCScriptThing@@0_N@Z;
//   retail `ret 0Ch` = the label's two references + bool, NF554-1). Defined on the engine class (FABLE_RETAIL_NSCRIPT) with the engine
//   CScriptThing (slots 11 GetPThing +0x2C and 75 IsAlive +0x12C, the only CScriptThing calls); the CThing view, its component map and
//   LowerBound 0x0040F020 stay HEAD's row-local model (no CThing GetTC opt-in: F557-6 (b) does not apply).
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail008A0B10,166 bytes; LowerBound0040F020; CTCRegionFollower AddFollower006AEDC0,RemoveFollower006AEBA0. Native CThing differs from donor, donor CThing header is quarantined because its layout differs.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"
#define CThing CThingDonor
#include "engine/_quarantine/CThing.h"
#undef CThing
// Native bitset has9words/map44/life91 versus donor10words/map48/lifeA1; retain named native view below.
#include "fable_string.h"
#include "engine/C3DVector.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef std::pair<ETCInterfaceType, CTCBase*> ComponentEntry;template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:ComponentEntry *Start,*Finish;ComponentEntry* LowerBound(const ETCInterfaceType& key);};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap; //0040F020
class CThing { public: const C3DVector& GetPos() const; };
struct CThingNative : public CThing { public: void* VTable; unsigned char Base[0x1c]; unsigned int UsingComponents[9]; ComponentMap Components; unsigned char AfterComponents[0x45]; unsigned char Dead:1; unsigned char OtherLifeFlags:7; }; //004C73D0
// NF122 (2026-11-20, q6325): the 0x7A (TCI_REGION_FOLLOWER) component's 0x006AEDC0 is Ego_r.pdb / FableWin.pdb
//   ?AddFollower@CTCRegionFollower@@QAEXAAVCThing@@@Z, declared by engine/CTCRegionFollower.h (partial mode FOLLOWERS_ONLY: this row
//   still models CThing locally); was the stand-in CTCRegionFollowerMethods::AddFollower / RemoveFollower(CThingNative&) (0x006AEBA0 too: ?RemoveFollower@CTCRegionFollower@@QAEXAAVCThing@@@Z).
#define FABLE_RETAIL_CTCREGIONFOLLOWER_FOLLOWERS_ONLY
#include "engine/CTCRegionFollower.h"
void CGameScriptInterface::SetEntityAsRegionFollowing(const CScriptThing& leader,const CScriptThing& follower,bool follow)const{
 if(leader.IsAlive()&&follower.IsAlive()){
 CThingNative* owner=static_cast<CThingNative*>(leader.GetPThing());CThingNative* target=static_cast<CThingNative*>(follower.GetPThing());
 if(owner&&!owner->Dead&&target&&!target->Dead&&(owner->UsingComponents[3]&0x4000000)){
 ComponentMap* map=&owner->Components;ComponentEntry* it=map->LowerBound((ETCInterfaceType)122);ComponentEntry* end=map->Finish;
 CTCRegionFollower* region=static_cast<CTCRegionFollower*>(((void*)(it==end||it->first>122?end:it)->second));
 if(follow)region->AddFollower(*target);else region->RemoveFollower(*target);
 }}}
