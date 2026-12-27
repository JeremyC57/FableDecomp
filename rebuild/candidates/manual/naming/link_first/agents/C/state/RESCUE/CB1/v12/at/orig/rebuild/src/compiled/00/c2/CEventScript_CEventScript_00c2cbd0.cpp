// CEventScript::CEventScript(CScriptOwner* owner) -- libpk event script constructor: the pure script-root interface
// (vtable 0x012B463C, EH state 0), the owner kept at +0x04, the event container at +0x08 (a PKCTRList over its embedded
// PKCTRRedblackTree built with no allocator, states 1-2), the flag override at +0x38 (0x00C2C6B0, state 3); then the
// script registers itself with the owner's script registry (owner +0x10, PKCTRList::Add, slot 9).
// Leaf: ??0CEventScript@@QAE@PAUCScriptOwner@@@Z
// Flags: /EHsc
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_OWNER_MEMBER
#include "libpk/CEventScript.h"

CEventScript::CEventScript(CScriptOwner* owner)
    : m_pOwner(owner)
{
    m_pOwner->m_registry.Add(this);
}