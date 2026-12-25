// NCreatureMode::CModeDragonHover::~CModeDragonHover() -- implicit destructor: PTarget, then the Filter (its Group string and the CAnimFilterBase vtable reset), then ~CModeStandBase
// Leaf: ??1CModeDragonHover@NCreatureMode@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E31A0, 34 bytes, thiscall; tail `jmp ~CModeStandBase` 0x0073D860.
// Identity (proven, two sources): the only caller is 0x008E3870 inside the scalar deleting destructor 0x008E3860 of
//   NCreatureMode::CModeDragonFireBeam (slot 0 of vtable 0x01285900; RTTI .?AVCModeDragonFireBeam@NCreatureMode@@ :
//   CModeDragonHover : CModeStandBase : CTCCreatureModeManager::CModeBase). That ??_G destroys FireBeam's own PBeamWeaponEffect
//   (+0x84) inline and then calls this body, so it is the base-class destructor; it stores no vtable, so it is the implicit
//   one. FableWin.pdb ??1CModeDragonHover@NCreatureMode@@UAE@XZ (0x024BF860, right after ??_G 0x024BF820; Ego_r inlines it). Members
//   (Ego_r.pdb, no STL container): Filter (CAnimFilterOfGroup) +0x68, PTarget (CIntelligentPointer<CThing>) +0x74,
//   UseHeadTurning +0x7C; sizeof 0x80; FireBeam adds Timer +0x80, PBeamWeaponEffect +0x84, LastExplodeFrame +0x8C, BeamActive
//   +0x90 (0x94). CModeDragonHover's own ??_G 0x00741C10 (vtable 0x0126845C) inlines its destructor, so this out-of-line copy is
//   the only ??1CModeDragonHover symbol in retail. The catalog label "CThingNoiseDef::~CThingNoiseDef" is propagated and wrong.
// Callees: ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10, ??1CCharString@@QAE@XZ 0x0099EAE0, ??_7CAnimFilterBase@@6B@ 0x0122FFCC,
//   ??1CModeStandBase@@UAE@XZ 0x0073D860 (tail).
// Shape: the derived class's ??_G expands ~CModeDragonFireBeam and calls this base dtor out of line. A class derived in this file stands for
//   CModeDragonFireBeam (its constructor 0x008D8620 and its table 0x01285900 are rows of their own), so that the compiler writes ~CModeDragonHover here.
// Layout (NF247, q12682 header port): engine/NCreatureMode_CModeDragonHover.h (FABLE_RETAIL_JACKDRAGON_HOVER_PASS27 + the NF247 opt-in
//   FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_VIRTUALS: the (CThing&) ctor and slot 2-5 overrides), on CTCCreatureModeManager.h
//   (FABLE_RETAIL_CMODEBASE_VIRTUALS), CModeStandBase.h (FABLE_RETAIL_CMODESTANDBASE + PASS22_VTABLE), CAnimFilterBase.h / CAnimFilterOfGroup.h
//   (INLINE_CTOR: the implicit, inline ~CAnimFilterOfGroup) and CIntelligentPointer.h.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE                  // NF242 (q12677): CModeStandBase's slot 2 / 7 / 9 overrides (0x00862EC0 / 0x00861900 / 0x0073DA00)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CCHARSTRING                            // GetAsCharArray / GetLength for the inline CAnimFilterOfGroup ctor
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_VIRTUALS
#include "fable_string.h"                                   // CCharString (~CCharString 0x0099EAE0)
#include "engine/ETCInterfaceType.h"
#include "engine/NCreatureMode_CModeDragonHover.h"

namespace {
void EmitDragonHoverDestructor(NCreatureMode::CModeDragonHover* p)
{
    p->CModeDragonHover::~CModeDragonHover();
}
}
