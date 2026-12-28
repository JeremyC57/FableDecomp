// NCreatureMode::CModeHoverBase::CModeHoverBase(CThing& thing) -- CModeBase(thing), own vtable, empty HoverStates vector, CurrentName set to "", an empty AnimQueue list (self-linked sentinel), a null PParticleEffect
// Leaf: ??0CModeHoverBase@NCreatureMode@@QAE@AAVCThing@@@Z
// Respell (agent BEH64, run uHN; the BEH58 rM4 form): the ctor's parameter CThing* -> CThing& (Ego_r.pdb 0x009111A0 ??0CModeHoverBase@NCreatureMode@@QAE@AAVCThing@@@Z;
//   was the made-up ??0CModeHoverBase@NCreatureMode@@QAE@PAVCThing@@@Z), the base given &thing (the same pointer); the row-local CModeBase stand-in keeps its
//   CThing* ctor. Retail callers (calls to 0x008EAC40): 0x00744049 in CModeHoverNormal::CModeHoverNormal 0x00744040 (respelt in this run), 0x00744177 in
//   CModeWalkInAllDirections::Alloc 0x00744160 (unlanded tier-1 row) and 0x00743DB8 in 0x00743DB0, retail's out-of-line CModeWalkInAllDirections ctor (no row).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EAC40, length 99 bytes (`ret 4`). Catalog label "CTCKrakenTentacle::CTCKrakenTentacle"
// is a propagated label: the vtable store 0x01287D14 is RTTI .?AVCModeHoverBase@NCreatureMode@@ (base CTCCreatureModeManager::CModeBase);
// callers are the derived hover-mode ctors (CModeHoverNormal @ 0x00744040, vtable 0x012687FC; also 0x00743DB0, 0x00744130).
// Callees: CModeBase::CModeBase(CThing*) @ 0x0073EAC0, CCharString::CCharString() @ 0x0099E4B0, malloc @ 0x00BFEA0E (0x10-byte list
// node), CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CCharString::operator=(const char*) @ 0x0099EFE0 (literal "" @ 0x0122D70E).
// Layout (retail, below the PDB's 0x4C): CModeBase 0x1C; HoverStates +0x1C (12-byte vector, PDB 16), CurrentName +0x28 (PDB +0x2C),
// PCurrentState +0x2C and CurrentMovementType +0x30 (left uninitialised), AnimQueue +0x34 (4-byte STLport list: sentinel pointer only),
// PParticleEffect +0x38 (CIntelligentPointer<CThing>, vtable 0x01238C6C).
// Shape: init-list members with inline ctors (the vector as the STLport _Vector_base + _STLP_alloc_proxy model, which puts
// `mov ecx,edi` between its second and third zero store; zeros share ebx; list zeroes then mallocs its sentinel as in landed 0x0070A520),
// then `CurrentName = ""` in the body.
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27                   // 0x0041CCE4: ??_GCAnimFilterBase is size code (31 bytes, pop ecx)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/NCreatureMode_CModeHoverBase.h"
namespace NCreatureMode {
CModeHoverBase::CModeHoverBase(CThing& thing)
    : CModeBase(thing)
{
    CurrentName = "";
}
}
