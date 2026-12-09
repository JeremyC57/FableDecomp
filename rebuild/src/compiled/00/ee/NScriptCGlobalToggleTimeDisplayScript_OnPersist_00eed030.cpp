// NScript::CGlobal_ToggleTimeDisplayScript::OnPersist(CPersistContext& context) -- persists the "TimeDisplayActive" flag (+0x44, default false)
// Leaf: ?OnPersist@CGlobal_ToggleTimeDisplayScript@NScript@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EED030, 33 bytes, thiscall, `ret 4`.
// Identity: slot 4 (OnPersist) of the script vftable 0x012F57A0 that the Alloc 0x00EED060 stores (slot 0 ??_G 0x00EED090, slots 1..3
//   RegisterMain 0x00EECF70 / Main 0x00EECF20 / Init 0x00EECF10). Ego_r.pdb and FableWin.pdb both hold
//   ?OnPersist@CGlobal_ToggleTimeDisplayScript@NScript@@UAEXAAVCPersistContext@@@Z; the literal "TimeDisplayActive" is the Ego_r member.
// Callee: CPersistContext::Transfer<bool>(const char*, bool&, const bool&) 0x004045C0 (bound), the default a temporary in a dead stack slot.
// Port (agent BEH68, run uTD; PRIORITY beh68): was the made-up ?PersistTransfer_TimeDisplayActive_00eed030@CPersistable_00eed030@@ on a
//   pad-modelled local struct with its own CPersistContext stand-in. Now the script class on the shared engine/CLevelScriptNoMasterBase.h
//   (the same row-local class model as the Alloc 0x00EED060; no engine header models CGlobal_ToggleTimeDisplayScript yet) and the shared
//   engine/CPersistContext.h. Same bytes.
// Port (agent BEH70, run scripts; PRIORITY beh69 headers): the row-local NScript::CGlobal_ToggleTimeDisplayScript -> the new shared
//   engine/CGlobal_ToggleTimeDisplayScript.h (base CLevelScriptNoMasterBase in Ego_r.pdb and FableWin.pdb; Game +0x40, TimeDisplayActive +0x44,
//   sizeof 0x48). Same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#include "engine/CLevelScriptNoMasterBase.h"
#include "engine/CPersistContext.h"
#include "engine/CGlobal_ToggleTimeDisplayScript.h"
namespace NScript {
void CGlobal_ToggleTimeDisplayScript::OnPersist(CPersistContext& context)
{
    context.Transfer("TimeDisplayActive", TimeDisplayActive, false);
}
}
