// NCreatureMode::CModeScorpionKingVulnerable::CModeScorpionKingVulnerable(CThing*) -- CModeStandBase(thing), the "VULNERABLE" group filter, empty target, obstruction list and eye / sting emitters, PCreature = the owner
// Leaf: ??0CModeScorpionKingVulnerable@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ??0CModeScorpionKingVulnerable@NCreatureMode@@QAE@PAVCThing@@@Z respelled to the PDB spelling ??0CModeScorpionKingVulnerable@NCreatureMode@@QAE@AAVCThing@@@Z (the one the
//   table binds here; engine/NCreatureMode_CModeScorpionKingVulnerable.h declares it so). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// NF542 (2026-11-30; item 1, F539-7, unit 008d8120): the landed 0x008E3A20 (the implicit destructor row) also defines this self (retail's own body, EQ) for its vtable; both
//   copies become pick-any (NF535-1 / NF537-3 form): the definition is row-carried `inline` with an anonymous-namespace inline_depth(0)
//   use below, so this object emits the self pick-any (leaf raw-equal) and the unit link removes HEAD's strong duplicate.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D8120, 201 bytes (`ret 4`). Vtable 0x0128582C (NCreatureMode::CModeScorpionKingVulnerable).
// Callees: CModeStandBase::CModeStandBase(CThing*) 0x00861E00; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Layout (PDB 0xBC; retail 4 bytes smaller from the 12-byte STLport vector): RecoveryCount +0x68, Filter +0x6c,
// PCreature +0x78, bRecovering +0x7c, PTarget +0x7d, Obstructions +0x88, PEyeEmitter +0x94, PStingEmitter +0x9c,
// FrameCount +0xa4, EffectsDone +0xa8, TailEffectIndex +0xac, CollisionRadius +0xb0, TailCurlFinished +0xb4.
// The intelligent pointers are byte-aligned (their classes are declared under pack(1) in this TU, as the
// odd +0x7d offset shows) while the vector keeps its 4-byte alignment (+0x88).
// Shape: PCreature is the ctor-body assignment stored last from ebp; the vector's zero words are immediates
// (the CRC null test used `test ecx,ecx`, no zero register).
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeScorpionKingVulnerable.h in place of the local copies; the class table 0x0128582c has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CMODESCORPIONKINGVULNERABLE_PASS22_IMPLICIT_DTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CThingCreatureBase.h"
#include "engine/NCreatureMode_CModeScorpionKingVulnerable.h"
#include <new>                                         // placement new (the scaffolding use below)
namespace NCreatureMode {
inline CModeScorpionKingVulnerable::CModeScorpionKingVulnerable(CThing& thing)
    : CModeStandBase(thing), Filter("VULNERABLE")
{
    PCreature = (CThingCreatureBase*)&thing;
}
}
namespace {
// Fidelity: scaffolding, not retail (NF542; the NF535-1 / NF537-3 / NF540 W3 form, as 0x00550A70): this internal, never-called use makes
//   VC7.1 emit the constructor as a pick-any COMDAT, so the copies are one symbol at link. That retail compiled it inline is not proven (DEBT).
#pragma inline_depth(0)
void EmitCModeScorpionKingVulnerableConstructor(void* where, CThing& thing)
{
    new (where) NCreatureMode::CModeScorpionKingVulnerable(thing);
}
#pragma inline_depth()
}
