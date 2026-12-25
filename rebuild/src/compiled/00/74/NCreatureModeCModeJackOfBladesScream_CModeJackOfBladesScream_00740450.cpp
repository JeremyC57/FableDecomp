// NCreatureMode::CModeJackOfBladesScream::CModeJackOfBladesScream(CThing*) -- CModeStandBase(thing), the "JACK_OF_BLADES_SCREAM" group filter, empty sword / emitter pointers, sword not falling
// Leaf: ??0CModeJackOfBladesScream@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Naming (NF157, 2026-11-20; PRIORITY q11883 / q11887): the thing parameter is a reference, as Ego_r.pdb 0x00754400 and FableWin.pdb 0x024BB0C0
//   spell the constructor (??0CModeJackOfBladesScream@NCreatureMode@@QAE@AAVCThing@@@Z; was PAVCThing). The row's local CModeStandBase
//   stand-in (0x00861E00, binding unchanged) still takes the pointer, so the body passes &thing (same bytes). Both landed callers, 0x00742880
//   (Alloc) and 0x008C0D10 (CCreatureAction_JackScream::Initialise), bind this spelling in the same hand-back.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00740450, 164 bytes (`ret 4`). Vtable 0x01267D5C (NCreatureMode::CModeJackOfBladesScream).
// Callees: CModeStandBase::CModeStandBase(CThing*) 0x00861E00; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Layout (PDB 0xBC, matches retail): Filter +0x68, PSword +0x74, InitialSwordRHS +0x7c (CRightHandedSet, POD,
// no ctor), SwordFalling +0x94, SwordFallTimer +0x98, PEmitter +0x9c, SwordFallPos +0xa4, InitialSwordPos +0xb0.
// Shape: the two scalar initialisers are stored between PEmitter's `lea` and its base-ctor call; the vectors
// are trivially constructed.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeJackOfBladesScream.h in place of the local copies; the class table 0x01267d5c has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeJackOfBladesScream.h"
namespace NCreatureMode {
CModeJackOfBladesScream::CModeJackOfBladesScream(CThing& thing)
    : CModeStandBase(thing), Filter("JACK_OF_BLADES_SCREAM"), SwordFalling(false), SwordFallTimer(0)
{
}
}
