// NCreatureMode::CModeSummonerLightningOrb::CModeSummonerLightningOrb(CThing&, CThing&) -- CModeStandBase(thing), the lightning-orb group filter, PTarget = target, two empty charge-effect pointers
// Leaf: ??0CModeSummonerLightningOrb@NCreatureMode@@QAE@AAVCThing@@0@Z
// Naming (PLAN7 Q2, 2026-12-18): port onto the shared header engine/NCreatureMode_CModeSummonerLightningOrb.h (the SummonerSummon 0x008CC0B0
//   recipe), whose declaration gives the self its PDB spelling ??0CModeSummonerLightningOrb@NCreatureMode@@QAE@AAVCThing@@0@Z (Ego_r + FableWin;
//   symbol map P1 cf,ref1,cdxr). Was the pointer form ...@@QAE@PAVCThing@@0@Z on the row-local CCharString / CCRC / CAnimFilterOfGroup /
//   CIntelligentPointer / CModeStandBase models, which go.
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CC180, 175 bytes (`ret 8`). Vtable 0x01282BDC (NCreatureMode::CModeSummonerLightningOrb).
// Callees: CModeStandBase::CModeStandBase(CThing*) 0x00861E00; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 / SetPItem 0x00A01B90.
// Layout (PDB 0x90): Filter +0x68, PTarget +0x74, PChargeEffect +0x7c, POrbChargeEffect +0x84
// (all CIntelligentPointer<CThing>, vtable 0x01238C6C), Timer +0x8c.
// Shape: Timer is not initialised by this ctor (no store at +0x8c); the three pointers are built in
// declaration order, only the first one through the CThing* ctor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // 0x0041CCE4 as in Fable.exe
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeSummonerLightningOrb.h"

namespace NCreatureMode {
CModeSummonerLightningOrb::CModeSummonerLightningOrb(CThing& thing, CThing& target)
    : CModeStandBase(thing)
    , Filter("LIGHTNING_ORB")
    , PTarget(&target)
{
}
}
