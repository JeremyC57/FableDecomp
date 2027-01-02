// CTCHeroSpecialMovement::CTCHeroSpecialMovement(CThing& owner) -- the base constructed with the owner, two cleared flag bytes at +0xc/+0xd, cleared words at +0x14 and +0x18, this class's vtable
// Leaf: ??0CTCHeroSpecialMovement@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model (CTCBase_00686800, which bound a made-up constructor name to
//   0x00686800) is gone; the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E08E0, length 37 bytes.
// Callees: the base constructor @ 0x00686800 (the owner; the manifest label "CEngineSubPrimitive2DClockSprite" is propagated). Vtable 0x0126FE3C = CTCHeroSpecialMovement
// (rtti-vtables.tsv). Shape: the zero register serves the two bytes and two words, the vtable store is scheduled between the +0x14 and +0x18 stores. The chunk
// label "CEnginePrimitiveManagerParticleGroup" is propagated.
// Unit: the destructor 0x007E0B20 is a thin row of this file. FableWin.pdb has both in tc_hero_special_movement.obj: the constructor with its lines (tc_hero_special_movement.cpp 18 and 19), the destructor without any.
//   The destructor is the compiler's, so the class does not declare one.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                                 // CTCBase : CBaseClassNonCopyable (vtable 0x0125BE0C)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"                             // CDefPointer<T> over CDefPointeeBase

class CHeroSpecialMovementDef;                              // RTTI : CDefClassBase (Ego_r 0x38 bytes)

class CTCHeroSpecialMovement : public CTCBase {             // vtable 0x0126FE3C
public:
    CTCHeroSpecialMovement(CThing& thing);                  // ??0CTCHeroSpecialMovement@@QAE@AAVCThing@@@Z
    virtual void OnCreate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    bool IsSprinting() const;
    bool IsRunning() const;
    void SetSprinting(bool sprinting);
    void SetRunning(bool running);
    bool IsAvailableForSprint() const;
    float GetSprintTimerPercentage() const;
    bool                                    Sprinting;               // +0x0C
    bool                                    Running;                 // +0x0D
    float                                   SprintFramesRemaining;   // +0x10
    long                                    RunTimer;                // +0x14
    CDefPointer<const CHeroSpecialMovementDef> PHeroSpecialMovementDef; // +0x18
};
FABLE_STATIC_ASSERT(sizeof(CTCHeroSpecialMovement) == 0x1c);

CTCHeroSpecialMovement::CTCHeroSpecialMovement(CThing& thing)
    : CTCBase(thing), Sprinting(false), Running(false), RunTimer(0)
{
}