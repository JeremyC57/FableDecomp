// Leaf: ??_GCEventShotStruck@NEntityEvents@@UAEPAXI@Z
// NEntityEvents::CEventShotStruck::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit
//   empty ~CEventShotStruck and the inline empty ~CEventBase leave only the CEventBase vtable store (0x0124F2C4), then operator delete when bit 0
//   of the flags is set; returns this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007C28A0, 31 bytes (speed form).
// Identity (LF8_EVTGDEL_1): slot 0 of the CEventShotStruck vftable 0x0126E188 (RTTI .?AVCEventShotStruck@NEntityEvents@@, rebuild/manifest/rtti-vtables-full.tsv;
//   the body fills only that slot). Was the global stand-in ??_GCEventBase@@UAEPAXI@Z, a wrong landed name shared by 11 addresses; only 0x0057A502 is the
//   CEventBase deleting destructor itself (vtable 0x0124F2C4). The class name is the RTTI type descriptor's.
// Name: Ego_r.pdb ??_E (0x00518C40) + FableWin.pdb ??_G (0x027020E0); VC7.1 emits the body as ??_G with ??_E a weak alias (no array
//   new in the unit), so the leaf is the defined ??_G (as 0x0057A502).
#define FABLE_RETAIL_CINTELLIGENTPOINTER                        // the member models engine/CHitParameters.h (HitBase's include) needs
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING                                     // CIntelligentPointer<CThing> needs the complete CThing
#include "engine/CThing.h"
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION        // engine/NEntityEvents_CEventHitBase.h's CEventBase with the inline empty destructor and slots 0..4
// Fidelity: row device, not retail (kit LF8_EVTGDEL_1). VC7.1 compiles a class's implicit deleting destructor under the optimise state at
//   the class definition. This object also emits ??_GCEventBase@NEntityEvents@@ (through the CEventBase vtable the destructor stores), whose
//   home 0x0057A502 is size-form (29 bytes, `pop ecx`). Without the region the copy is speed-form (31 bytes, NEQ to the home; measured);
//   with it the copy is EQ. The same device as the size region of engine/NEntityEvents_CEventCreatureCharging.h (kit LF2_CHARGING_1),
//   written here because ShotStruck's header takes CEventBase from engine/NEntityEvents_CEventHitBase.h. ??_GCEventShotStruck stays speed-form.
#pragma optimize("s", on)
#include "engine/NEntityEvents_CEventHitBase.h"
#pragma optimize("", on)
#define FABLE_RETAIL_CEVENTSHOTSTRUCK_GETTYPE_DECL          // GetType out of line (strong home 0x007BEB10): no pick-any copy here (kit LF10_EVTBASE_1)
#include "engine/NEntityEvents_CEventShotStruck.h"           // (its HitBase include is the one above)

namespace {
void* MakeOne(C3DVector& pos)
{
    return new NEntityEvents::CEventShotStruck(pos);
}
}
