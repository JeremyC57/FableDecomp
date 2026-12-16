// CTCInventoryAbilities::GetMenuEntryFromCategory(EUISpellCategory, CComponent*) const -- finds the attack / surround / physical spells menu entry (PC or console name) under a list
// Leaf: ?GetMenuEntryFromCategory@CTCInventoryAbilities@@QAEPAVCComponent@NUISystem@@W4EUISpellCategory@1@PAV23@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EE288, 149 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`), `ret 8`.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (built in the argument area), the list's
//          NUISystem::CComponent vtable slot 3 (+0x0C, find child by name, CCharString by value).
// Globals: the player GUI @ 0x013B8790 (+0x2BE: LiveGuiMode, PDB +0x2CE); the six entry names.
// Shape: `switch (category)` over 0..2 in source order (`xor ecx,ecx ; sub eax,ecx ; je ; dec ; je ; dec ; je`,
// default `return 0`); each case is `if (pc) return list->FindChild(CCharString("PC_...", -1)); return
// list->FindChild(CCharString("UI_...", -1));`: VC hoists the identical lead (list and vtable loads, `push ecx ; mov
// ecx,esp ; push -1`) above the branch and merges all six ctor/call tails (a ternary on the literal, or on two
// CCharString temporaries, compiles differently). The zero register also serves the flag compare.
// Layout (supersedes any local-model note above): engine/CPlayerGui.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
#define CPlayerGui CPlayerGuiDonor
#include "engine/CPlayerGui.h"
#undef CPlayerGui
#pragma optimize("y", off)
#pragma optimize("s", on)

class CCharStringData;

class CCharString { public:
    CCharStringData* PStringData;
    CCharString(const char* text, long length);      // 0x0099EBF0
    CCharString(const CCharString& other);           // (declared: by-value arguments are built in place)
    ~CCharString();
};

namespace NUISystem {
class CComponent { public:                           // NUISystem::CComponent
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual CComponent* FindChild(CCharString name); // slot 3 (+0x0C)
};
}
using NUISystem::CComponent;

#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui : public CPlayerGuiDonor {
 public:
};


class CTCInventoryAbilities { public:
    enum EUISpellCategory {                          // nested (both PDBs: W4EUISpellCategory@1@)
        UI_SPELL_CATEGORY_ATTACK   = 0,
        UI_SPELL_CATEGORY_SURROUND = 1,
        UI_SPELL_CATEGORY_PHYSICAL = 2
    };
    void* __vftable;                                 // +0x00
    void* ParentThing;                               // +0x04 CTCBase

    CComponent* GetMenuEntryFromCategory(EUISpellCategory category, CComponent* list);
};

// Naming (N3 S1_SIG4): Ego_r + FableWin ?GetMenuEntryFromCategory@CTCInventoryAbilities@@QAEPAVCComponent@NUISystem@@W4EUISpellCategory@1@PAV23@@Z
// (non-const, NUISystem::CComponent, the enum nested in the class).
CComponent* CTCInventoryAbilities::GetMenuEntryFromCategory(EUISpellCategory category, CComponent* list)
{
    switch (category) {
    case UI_SPELL_CATEGORY_ATTACK:
        if (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().LiveGuiMode)
            return list->FindChild(CCharString("PC_MENU_ENTRY_ATTACK_SPELLS", -1));
        return list->FindChild(CCharString("UI_MENU_ENTRY_ATTACK_SPELLS", -1));
    case UI_SPELL_CATEGORY_SURROUND:
        if (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().LiveGuiMode)
            return list->FindChild(CCharString("PC_MENU_ENTRY_SURROUND_SPELLS", -1));
        return list->FindChild(CCharString("UI_MENU_ENTRY_SURROUND_SPELLS", -1));
    case UI_SPELL_CATEGORY_PHYSICAL:
        if (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().LiveGuiMode)
            return list->FindChild(CCharString("PC_MENU_ENTRY_PHYSICAL_SPELLS", -1));
        return list->FindChild(CCharString("UI_MENU_ENTRY_PHYSICAL_SPELLS", -1));
    }
    return 0;
}