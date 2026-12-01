// CGameScriptInterface::CanThingBe_Heard_ByOtherThing(const CScriptThing&,const CScriptThing&) -- query cached perception or sound range
// Leaf: ?CanThingBe_Heard_ByOtherThing@CGameScriptInterface@@UBE_NABVCScriptThing@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0089CD70, 247 bytes. Callees: CScriptThing::IsAlive / GetPThing (vftable slots), the
//   non-const CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (the expanded GetTC of TCI_PERCEIVE_THING, bit 52 of the
//   UsingComponents bitset), CTCPerceiveThing::GetPerceivedThing 0x007446A0, CTCPerceiveThing::GetSoundRadius 0x00744440, CThing::GetPos.
// HP33 (2026-12-01, F560-4): onto engine/CGameScriptInterface.h / engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT; NF560's recipe draft) with the
//   flat CTCPerceiveThing's GetPerceivedThing and HP33's FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETSOUNDRADIUS (Ego_r.pdb / FableWin.pdb
//   ?GetSoundRadius@CTCPerceiveThing@@QBEMXZ, 0x00744440's landed self). Was the stand-in self
//   ?CanThingBe_Heard_ByOtherThing@CGameScriptInterfaceMethods@@QBE_NABUScriptMethods@@0@Z and the callee ?GetSoundRadius@PerceiveMethods@@QBEMXZ.
// HP34 (2026-12-01, HP33 follow-up / DEBT RHP33-2): the row-local CThing view (GetPos), CThingNative and the explicit
//   CVectorMap<ETCInterfaceType, CTCBase*, ...> specialization are retired for engine/CThing.h: the component lookup is the header's
//   expanded GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED: the UsingComponents test, the out-of-line non-const LowerBound, the end-or-greater
//   choice), as the landed CGameScriptInterface rows (0x0089D750, 0x0089FEB0) and HP33's IsValid rows read components.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"

// NF168: 0x007446A0 is the base's own Ego_r.pdb / FableWin.pdb ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ (flat-branch opt-in
// FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETPERCEIVEDTHING); the stand-in's own GetPerceivedThing declaration is dropped.
#define FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETPERCEIVEDTHING
#define FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETSOUNDRADIUS
#include "engine/CTCPerceiveThing.h"
bool CGameScriptInterface::CanThingBe_Heard_ByOtherThing(const CScriptThing& source,const CScriptThing& listener) const {
 if(!source.IsAlive()||!listener.IsAlive())return false;
 CThing* other=listener.GetPThing();CThing* thing=source.GetPThing();
 CTCPerceiveThing* tc;
 if(other->GetTC(TCI_PERCEIVE_THING,&tc)){
 const CThing* perceived=tc->GetPerceivedThing();if(perceived&&perceived==thing)return tc->Heard;
 float radius=tc->GetSoundRadius();const C3DVector& a=other->GetPos();const C3DVector& b=thing->GetPos();
 float x=b.X-a.X,y=b.Y-a.Y,z=b.Z-a.Z;if(z*z+y*y+x*x<=radius*radius)return true;
 }return false;
}
