// NUISystem::CComponentContainer::AddTextLine(const CWideString& text, CRGBColour colour, unsigned long spriteIndex, long indent) -- adds a text line: a "UI_TEXT_INSIDE_CONTAINER_TEMPLATE" text (text window indented when indent is set) in the colour; with a sprite index, a "UI_TEXT_SPRITE_CONTAINER" holding that sprite and the text (shifted right past the sprite) is added instead
// Leaf: ?AddTextLine@CComponentContainer@NUISystem@@UAEXABVCWideString@@VCRGBColour@@KJ@Z
// Flags: /O2 /Oy /W3 /d2inlT55
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00546320, 648 bytes (0x288, int3 padding to 656), thiscall `ret 10h`, /O2 esp
//   frame (sub esp,28h). Slot 143 of the CComponentContainer vtable 0x01247AF4. Identity: Ego_r.pdb
//   ?AddTextLine@CComponentContainer@NUISystem@@UAEXABVCWideString@@VCRGBColour@@KJ@Z (the unsigned-long sprite overload;
//   the catalog's "UIContainer_SetupTextSprite" is descriptive).
// Callees: CManager::GetInstance 0x0041E5F2 (__fastcall), NUISystem::CManager::CreateComponent(const CCharString&, bool)
//   0x0041DB1D, CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, operator new 0x00BFEA1A / delete
//   0x00BFE9BC, CCountedPointer<CComponent>(CComponent*) 0x00429C15 (the 2nd and 3rd; the 1st inlines) with the delete
//   function 0x00428B10, map<unsigned long, CUIState>::operator[] 0x0042D5B1; virtual slots: CComponent AddChild 59
//   (+0xec) / GetStates 82 (+0x148), CText SetValue(const CWideString&, bool, bool) 144 (+0x240) / SetTextWindow(C2DBoxF&)
//   147 (+0x24c), CSprite SetGraphicIndex(unsigned long) 145 (+0x244) / GetWidth() 147 (+0x24c). Strings
//   "UI_TEXT_INSIDE_CONTAINER_TEMPLATE" 0x01247D70, "UI_TEXT_SPRITE_CONTAINER_SPRITE" 0x01247D50,
//   "UI_TEXT_SPRITE_CONTAINER" 0x01247D34; floats 4294967296.0 0x0122DCB4 (unsigned convert), 4.0 0x0123088C.
// Layout: CUIState (the landed CSpellContainer::AddChildDynamically 0x00545F00 model) Position +0x08, Colour +0x18;
//   C2DBoxF {TLX, TLY, BRX, BRY} (Ego_r.pdb); CCountedPointer {Data, Info}, Info {RefCount, DeleteFunc, Data}.
// Shape: three counted component pointers (text, sprite, container: the 1st ctor inlines, VC7.1's own choice); the text
//   window box is built before the indent test; the text and sprite components are named casts of the pointers' Data
//   (cached in esi across their virtual calls) while the sprite branch re-reads the text pointer for its two state
//   writes; every GetStates()[0] key is a temporary in the dead `indent` slot. The map's operator[] has its body in
//   stlport/fable_map.h (FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28): with only a declaration VC7.1 stores the 2nd and 3rd keys before their argument push.
void __cdecl operator delete(void* p);                                               // 0x00BFE9BC
void* __cdecl operator new(unsigned int size);                                        // 0x00BFEA1A

// Inline-budget: /d2inlT55 (smallest; T50 to T54 give 611 bytes) -- the size-compiled constructor of the component pointer 0x00429C15 is called at 0x00546428 and 0x005464D5;
// T55 to T61 give the row its 648 bytes, from T62 on and with the default both sites expand it (733 bytes). /d2inlS4, S10 and S20 change nothing.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CCOMPONENTCONTAINER
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C2DVECTOR
#include "engine/NUISystem_CComponentContainer.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CUIState.h"
#include "engine/NUISystem_CManager.h"
#include "stlport/fable_map.h"

namespace NUISystem {
void CComponentContainer::AddTextLine(const CWideString& text, CRGBColour colour, unsigned long spriteIndex, long indent)
{
    CManager* manager = CManager::GetInstance();
    CCountedPointer<CComponent> textLine(manager->CreateComponent("UI_TEXT_INSIDE_CONTAINER_TEMPLATE", false));
    CText* textComponent = static_cast<CText*>(textLine.Get());
    C2DBoxF window(0.0f, 0.0f, (float)indent, 100.0f);
    if (indent != 0)
        textComponent->SetTextWindow(window);
    textComponent->SetValue(text, true, true);
    textComponent->GetStates()[0].Colour = colour;
    if (spriteIndex != 0) {
        CCountedPointer<CComponent> sprite(manager->CreateComponent("UI_TEXT_SPRITE_CONTAINER_SPRITE", false));
        CSprite* spriteComponent = static_cast<CSprite*>(sprite.Get());
        spriteComponent->SetGraphicIndex(spriteIndex);
        float x = (float)spriteComponent->GetWidth() + 4.0f;
        textLine->GetStates()[0].Position.X = x;
        textLine->GetStates()[0].Position.Y = 4.0f;
        CCountedPointer<CComponent> container(manager->CreateComponent("UI_TEXT_SPRITE_CONTAINER", false));
        container->AddChild(sprite);
        container->AddChild(textLine);
        AddChild(container);
    }
    else
        AddChild(textLine);
}
}
// VC7.1 gives template members the state at the end of the file: the pointer's and the map's members are size-shaped in Fable.exe.
#pragma optimize("s", on)
