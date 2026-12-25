// NGraphicAppearance::CTCGraphicAppearanceSprite::CTCGraphicAppearanceSprite(CThing& thing) -- thing-component and appearance-component bases, rotation/animation state cleared with unit anim speed, then registered with the owner's graphic appearance
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077C3E0, length 96 bytes. Callees: CTCBase::CTCBase(CThing&) @ 0x00686800
// (manifest label "CEngineSubPrimitive2DClockSprite", propagated), CTCGraphicAppearance::RegisterComponent @ 0x004BD390
// (manifest "DoubleLinkedListInsertNode").
// Vtables: CAGraphicAppearanceComponent 0x0125A170, CTCGraphicAppearanceSprite 0x0126AE94 (primary) and 0x0126AE78
// (in the component base). Only caller: the factory @ 0x004D4488 (operator new(0x30)).
// Layout from Ego_r.pdb (48 bytes): CTCBase +0x00..+0x0b, CAGraphicAppearanceComponent (vptr only) +0x0c,
// RotationAmountPerFrame +0x10, RotationAngle +0x14, OldRotationAngle +0x18, AnimStage +0x1c, LastAnimStage +0x20,
// AnimSpeed +0x24 (floats), FadeOutWithAnim (bool) +0x28, PrimHandle (CPrimitive*) +0x2c.
// Owner side (retail CThing): PTCGraphicAppearance +0x64.
// Shape: plain initialisers; VC7.1 zeroes the float members through the shared integer zero register and sinks
// the 1.0f immediate store (AnimSpeed) below the derived vtable stores.
// Leaf: ??0CTCGraphicAppearanceSprite@NGraphicAppearance@@QAE@AAVCThing@@@Z
// TU: the destructor 0x0077C440 stands behind this constructor in Fable.exe. With both in one file the deleting destructor 0x0077C7E0 beside the class
//   table 0x0126AE94 takes the destructor in line (76 bytes), as Fable.exe has it.
#define FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESPRITE
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_PASS22
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceSprite.h"

namespace NGraphicAppearance {

class CTCGraphicAppearance { public:
    void RegisterComponent(CAGraphicAppearanceComponent& component);     // 0x004BD390
    void UnregisterComponent(CAGraphicAppearanceComponent& component);   // 0x004C0000
};

CTCGraphicAppearanceSprite::CTCGraphicAppearanceSprite(CThing& thing)
    : CTCBase(thing), CAGraphicAppearanceComponent(),
      RotationAmountPerFrame(0.0f), RotationAngle(0.0f), OldRotationAngle(0.0f), AnimStage(0.0f), LastAnimStage(0.0f),
      AnimSpeed(1.0f), FadeOutWithAnim(false), PrimHandle(0)
{
    ParentThing->GetTCGraphicAppearance()->RegisterComponent(*this);
}

CTCGraphicAppearanceSprite::~CTCGraphicAppearanceSprite()
{
    if (!ParentThing->IsDead())
        ParentThing->GetTCGraphicAppearance()->UnregisterComponent(*this);
}

}
