// CThingCreatureBase::NewCreatureInteraction(ECreatureInteractionType type) -- start a new creature interaction of the given type with this creature as its first participant: allocate it and hand it to the creature's counted interaction pointer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00662970, length 64 bytes.
// Callees: operator new @ 0x00BFEA1A (8 bytes), CCreatureInteraction::CCreatureInteraction(ECreatureInteractionType,
// CThingCreatureBase&) @ 0x00863200 (Ego_r.pdb `??0CCreatureInteraction@@QAE@W4ECreatureInteractionType@@AAVCThingCreatureBase@@@Z`;
// builds the 8-byte {participant list head, interaction type} record),
// CCountedPointer<CCreatureInteraction>::Reset(CCreatureInteraction*) @ 0x00669440 (manifest label propagated from
// another instantiation of the same body).
// Layout (retail, local model): the CCountedPointer<CCreatureInteraction> at +0x12c {object, count block +0x130}
// (engine/CThingCreatureBase.h has PCreatureInteraction at the PDB offset +0x150).
// Shape: `Reset(new T(a, b))` -- the null test of operator new's result tail-duplicates the out-of-line Reset call
// into both arms (`xor eax,eax ; push eax` for the failed allocation).
// NFB9 (2026-12-08, run dd2_ci): the local CInteractionPointer / SCountBlock wrapper models dropped; member +0x12C is engine/CCountedPointer.h's
//   CCountedPointer<CCreatureInteraction> (8 bytes, unchanged layout), its Reset declared only (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL), so the
//   call binds Ego_r 0x00545640 + FableWin 0x01DA3F90 ?Reset@?$CCountedPointer@VCCreatureInteraction@@@@QAEXPAVCCreatureInteraction@@@Z = 0x00669440's self
//   (was the made-up ?Reset@CInteractionPointer@@QAEXPAVCCreatureInteraction@@@Z). The 0x009A6610 / NFB7 precedent; the local CCreatureInteraction /
//   CThingCreatureBase models are unchanged.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "engine/CCountedPointer.h"
class CThingCreatureBase;
enum ECreatureInteractionType { CREATURE_INTERACTION_NONE };

class CCreatureInteraction { public:
    void* m_participants;                       // +0 list head
    ECreatureInteractionType m_type;            // +4
    CCreatureInteraction(ECreatureInteractionType type, CThingCreatureBase& first);   // 0x00863200
};


class CThingCreatureBase { public:
    unsigned char       _pad00[0x12c];
    CCountedPointer<CCreatureInteraction> m_creatureInteraction;  // +0x12c (8 bytes: Data, Info)
    void NewCreatureInteraction(ECreatureInteractionType type);
};

void CThingCreatureBase::NewCreatureInteraction(ECreatureInteractionType type)
{
    m_creatureInteraction.Reset(new CCreatureInteraction(type, *this));
}