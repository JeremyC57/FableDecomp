// CThingFilter_IsAvailableForCreatureInteraction::operator()(const CThing& thing) const -- true when thing and SourceThing are both children or both adults, are different things, and thing is available for the interaction Type
// Leaf: ??RCThingFilter_IsAvailableForCreatureInteraction@@QBE_NABVCThingAICreature@@@Z
// NF535 (2026-11-30; NF533-2, R489-3): the parameter retyped `T*` -> `const T&` (operator() const) inside the row-local
//   filter model (the filter class has no engine header; DEBT); the self is now its Ego_r.pdb + FableWin.pdb spelling. The callee 0x00830320 respelled to its PDB const spelling (was the QAE stand-in).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A7430, length 102 bytes.
// Callees: CThingCreatureBase::IsChild 0x00661F70 (thiscall, landed), CThingAICreature::IsAvailableForInteractionType 0x00830320.
// Layout: PDB CThingFilter_IsAvailableForCreatureInteraction { CThingAICreature* SourceThing (+0); ECreatureInteractionType Type (+4); }.
// CThing's 64-bit UID sits at +0x18 (compared low dword then high dword).
// Shape: the child test is `(a && b) || (!a && !b)` with each IsChild call repeated (not CSE'd: the calls are
// opaque); one `&&` return expression materialises every exit as an int; the 64-bit `!=` gives `cmp ; jne ; cmp ; je`; the bool is materialised as an int (`mov eax,1`).
enum ECreatureInteractionType { ECIT_DUMMY = 0 };

#include "engine/CThing.h"

class CThingCreatureBase : public CThing { public:
    bool IsChild() const;                           // 0x00661F70
};

class CThingAICreature : public CThingCreatureBase { public:
    bool IsAvailableForInteractionType(ECreatureInteractionType type) const;   // 0x00830320 Ego_r / FableWin ?IsAvailableForInteractionType@CThingAICreature@@QBE_NW4ECreatureInteractionType@@@Z
};

class CThingFilter_IsAvailableForCreatureInteraction { public:
    CThingAICreature*        SourceThing;           // +0x00
    ECreatureInteractionType Type;                  // +0x04
    bool operator()(const CThingAICreature& thing) const;
};

bool CThingFilter_IsAvailableForCreatureInteraction::operator()(const CThingAICreature& thing) const
{
    return ((thing.IsChild() && SourceThing->IsChild()) || (!thing.IsChild() && !SourceThing->IsChild()))
        && thing.GetUniqueID() != SourceThing->GetUniqueID()
        && thing.IsAvailableForInteractionType(Type);
}