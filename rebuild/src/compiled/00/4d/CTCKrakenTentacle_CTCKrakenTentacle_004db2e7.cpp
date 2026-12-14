// CTCKrakenTentacle::CTCKrakenTentacle(CThing* thing) -- CTCBase(thing), own vtable, null def pointer and thing pointers, strike state cleared, empty DummyName, DoneDeathStuff false
// NF83 (round 7, q11021 / q11022 binder): the local CBaseIntelligentPointer-derived vtable stand-in(s) replaced by the shared
//   engine/CIntelligentPointer.h CIntelligentPointer<CThing> / <CThingCreatureBase> (vtables ??_7?$CIntelligentPointer@VCThing@@@@6B@ 0x01238C6C,
//   ??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@ 0x0123E7D8).
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCKrakenTentacle@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB2E7, length 102 bytes (`ret 4`). Vtable 0x012407BC = .?AVCTCKrakenTentacle@@
// (RTTI: CTCBase, CBaseClassNonCopyable, CBaseClass); only caller 0x004DCD04 (the component factory).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800 (catalog "CEngineSubPrimitive2DClockSprite" is propagated),
// CIntelligentPointer<const CThing>::CIntelligentPointer(const CThing*) @ 0x004A96F0 (out of line, called with 0),
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (x2, inline CIntelligentPointer<CThing> ctors storing vtable
// 0x01238C6C), CCharString::CCharString() @ 0x0099E4B0.
// Layout: PDB CTCKrakenTentacle (0x50) matches retail: PTentacleDef +0x0C, PKraken +0x10, PObstruction +0x18, PRippleEffect +0x20,
// CanStrike/Tracking/IsStriking +0x28..+0x2A, QueuedStrikeTick +0x2C, LastStrikeTick +0x30, TickToRise +0x34, DesiredPos +0x38 and
// FacingAngle +0x44 (no init), DummyName +0x48, DoneDeathStuff +0x4C.
// Size TU (odd start address): `#pragma optimize("s", on)` gives the `push [esp+14h]` argument and the vtable kept in ebp.
// Shape: all zero stores share ebx; the CDefPointer's inline ctor zero is scheduled into the PKraken argument push.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004db2e7 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CTCKrakenTentacle@@QAE@AAVCThing@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: size-optimized component factory, with speed restored for pointer templates.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CTCKRAKENTENTACLE_TRACK_PASS26
#define FABLE_RETAIL_KRAKEN_TENTACLE_CTOR_PASS33
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCKrakenTentacle.h"

CTCKrakenTentacle::CTCKrakenTentacle(CThing& thing)
    : CTCBase(thing), PKraken(0), CanStrike(false), Tracking(false),
      IsStriking(false), QueuedStrikeTick(0), LastStrikeTick(0), TickToRise(0),
      DoneDeathStuff(false)
{
}
#pragma optimize("", on)
