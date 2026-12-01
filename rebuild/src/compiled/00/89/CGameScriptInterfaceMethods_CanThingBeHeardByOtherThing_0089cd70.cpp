// CGameScriptInterface::CanThingBe_Heard_ByOtherThing(const CScriptThing&,const CScriptThing&) -- query cached perception or sound range
// Leaf: ?CanThingBe_Heard_ByOtherThing@CGameScriptInterface@@UBE_NABVCScriptThing@@0@Z
// HP33 (2026-12-01, F560-4): onto engine/CGameScriptInterface.h / engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT; NF560's recipe draft) with the
//   flat CTCPerceiveThing's GetPerceivedThing and HP33's FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETSOUNDRADIUS (Ego_r.pdb / FableWin.pdb
//   ?GetSoundRadius@CTCPerceiveThing@@QBEMXZ, 0x00744440's landed self). Was the stand-in self
//   ?CanThingBe_Heard_ByOtherThing@CGameScriptInterfaceMethods@@QBE_NABUScriptMethods@@0@Z and the callee ?GetSoundRadius@PerceiveMethods@@QBEMXZ.
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail0089CD70,247 bytes;0040F020 lower_bound,0099A2E0 base destructor,00BFE9BC delete; CTCAIScratchpad donor layout.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef std::pair<ETCInterfaceType, CTCBase*> ComponentEntry;template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:ComponentEntry *Start,*Finish;ComponentEntry* LowerBound(const ETCInterfaceType& key);};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap; //0040F020
class CThing { public: const C3DVector& GetPos() const; };
struct CThingNative : public CThing { public: void* VTable; unsigned char Base[0x1c]; unsigned int UsingComponents[9]; ComponentMap Components; }; //004C73D0

// NF168: 0x007446A0 is the base's own Ego_r.pdb / FableWin.pdb ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ (flat-branch opt-in
// FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETPERCEIVEDTHING); the stand-in's own GetPerceivedThing declaration is dropped.
#define FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETPERCEIVEDTHING
#define FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETSOUNDRADIUS
#include "engine/CTCPerceiveThing.h"
bool CGameScriptInterface::CanThingBe_Heard_ByOtherThing(const CScriptThing& source,const CScriptThing& listener) const {
 if(!source.IsAlive()||!listener.IsAlive())return false;
 CThingNative* other=static_cast<CThingNative*>(listener.GetPThing());CThingNative* thing=static_cast<CThingNative*>(source.GetPThing());
 if(other->UsingComponents[1]&0x100000){
 ComponentMap* map=&other->Components;ComponentEntry* it=map->LowerBound((ETCInterfaceType)52);ComponentEntry* end=map->Finish;
 CTCPerceiveThing* tc=static_cast<CTCPerceiveThing*>(((void*)(it==end||it->first>52?end:it)->second));
 const CThing* perceived=tc->GetPerceivedThing();if(perceived&&perceived==thing)return tc->Heard;
 float radius=tc->GetSoundRadius();const C3DVector& a=other->GetPos();const C3DVector& b=thing->GetPos();
 float x=b.X-a.X,y=b.Y-a.Y,z=b.Z-a.Z;if(z*z+y*y+x*x<=radius*radius)return true;
 }return false;
}