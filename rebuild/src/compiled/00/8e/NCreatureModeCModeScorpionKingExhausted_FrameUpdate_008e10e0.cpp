// NCreatureMode::CModeScorpionKingExhausted::FrameUpdate() -- base update; count the recovery frames down, and once they are spent recover when the animation list is empty or its current animation may be replaced
// Leaf: ?FrameUpdate@CModeScorpionKingExhausted
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E10E0, 110 bytes (+ int3 padding), `ret`; vtable 0x012858A0 slot 3.
// Callees: CModeBase::FrameUpdate @ 0x0073AC50 (qualified), CVectorMap::LowerBound @ 0x0040F020 (inlined HasTC + GetTC, type
//   0x5a = bit 26 of the +0x28 dword = CTCAnimationComplex), CTCAnimationComplex::GetAnimation @ 0x0070B460,
//   CModeScorpionKingExhausted::Recover @ 0x008DF640 (landed).
// Name: FableWin.pdb `?FrameUpdate@CModeScorpionKingExhausted@NCreatureMode@@UAEXXZ` (slot 3).
// Layout: retail CModeScorpionKingExhausted (the landed Recover / ctor 0x008D82B0): RecoveryCount +0x68 (Ego_r.pdb +0x68).
// Shape: `T* p = 0; if (HasTC(k)) p = GetTC<T>(k);` (the `xor ecx,ecx` preload); a non-zero count is decremented and the
//   function returns (if/else), so the recover test sits in the else arm with its own epilogue.
// Name fix (NF93, round 8, q11261 / q11262): Recover is private in Ego_r.pdb (?Recover@CModeScorpionKingExhausted@NCreatureMode@@AAEXXZ);
//   the local declaration is wrapped in `private:` so the call binds the PDB spelling of the ported 0x008DF640.
class CTCBase;

#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CAnimateThing { public:
    long          UpdateMode;              // +0x00
    void*         AnimsBegin;              // +0x04
    void*         AnimsEnd;                // +0x08
    unsigned char _pad0c[0x44];
    unsigned char CurrentAnimType;         // +0x50
    unsigned char CurrentAnimFlags;        // +0x51
};
class CTCAnimationComplex { public:               // interface type 0x5a
    CAnimateThing& GetAnimation();         // 0x0070B460
};

struct CModeBase {                         // CTCCreatureModeManager::CModeBase, retail 0x1c
    virtual void v00();
    CThing*       ParentThing;             // +0x04
    unsigned char _body[0x14];
    void FrameUpdate();                    // 0x0073AC50
};
struct CModeStandBase : CModeBase {        // retail sizeof 0x68
    unsigned char _stand[0x4c];
};

namespace NCreatureMode {
struct CModeScorpionKingExhausted : CModeStandBase {   // vtable 0x012858A0
    long          RecoveryCount;           // +0x68
    unsigned char Filter[0x0c];            // +0x6c CAnimFilterOfGroup
    void*         PCreature;               // +0x78
    bool          bRecovering;             // +0x7c
private:
    void Recover();                        // 0x008DF640 Ego_r.pdb ?Recover@CModeScorpionKingExhausted@NCreatureMode@@AAEXXZ (private)
public:
    virtual void FrameUpdate();
};
}

void NCreatureMode::CModeScorpionKingExhausted::FrameUpdate()
{
    CModeBase::FrameUpdate();
    CTCAnimationComplex* tc = 0;
    if (ParentThing->HasTC(TCI_ANIMATION))
        tc = ((CTCAnimationComplex*)&ParentThing->GetTC(TCI_ANIMATION));
    CAnimateThing& animate = tc->GetAnimation();
    if (RecoveryCount)
        --RecoveryCount;
    else if (animate.AnimsBegin == animate.AnimsEnd || (animate.CurrentAnimFlags & 2))
        Recover();
}