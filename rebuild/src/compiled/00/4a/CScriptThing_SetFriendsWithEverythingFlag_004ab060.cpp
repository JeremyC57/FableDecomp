// CScriptThing::SetFriendsWithEverythingFlag(bool flag) -- script-handle proxy: forwards to the same virtual on the implementation object (PImp) when there is one
// Leaf: ?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z
// Inline-budget: scoped `#pragma inline_depth(0)` ... `#pragma inline_depth()` around the scaffolding caller only -- it keeps that one qualified call a call, so the object emits the inline definition pick-any (taking the address of a virtual gives a vcall thunk, not the function); the row's 18 bytes do not depend on it.
// Retail: Fable.exe @ 0x004AB060, vtable 0x01238C8C slot 67 (+0x10c); a null test then a tail jump through the
// implementation's vtable (`ret 4` when PImp is null). Same proxy shape as landed 0x004AAF40.
// Layout: engine/CScriptThing.h (+0x04 PImp, a CCountedPointer<CScriptThing>); the class is modelled with its virtuals
// so the slot offset comes from the declaration order (CScriptThing.h is a data-only header).
// Selection (S2_SUBDEF-4 home fix, kit MC2_SFWE_1): retail inlines this proxy into its callers (e.g. 0x00D4A270, 0x00D4EFE0), whose
//   translation units also emit it pick-any from the ??_7CScriptThing their inline copy constructors build. The home is now an inline
//   definition (body spelled as those callers' identical copies) emitted pick-any through the scaffolding caller below, so it links
//   with them instead of giving LNK2005; bytes and relocations are unchanged (18 B).
class CCPPointerInfo;
template <class T> class CCountedPointer { public:
    T*              Data;
    T* operator->() const { return Data; }              // inline accessors: a direct `.Data->` read loads into eax
    bool IsValid() const { return Data != 0; }
    CCPPointerInfo* Info;
};
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"

inline void CScriptThing::SetFriendsWithEverythingFlag(bool flag)
{
    CScriptThing* imp = PImp.Data;
    if (imp)
        imp->SetFriendsWithEverythingFlag(flag);
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline virtual's pick-any COMDAT, as its callers' copies; never called)
#pragma inline_depth(0)
void EmitPickAnyCopy(CScriptThing& thing, bool flag) { thing.CScriptThing::SetFriendsWithEverythingFlag(flag); }
#pragma inline_depth()
}
