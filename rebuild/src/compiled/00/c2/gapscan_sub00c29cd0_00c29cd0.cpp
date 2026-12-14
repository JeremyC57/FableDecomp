// Constant-return member: returns 0x1. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c29cd0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?CanMoveResource@PKCHandleBasedMemoryPool@@UAEHPAXJ@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk handle pool. See PROOF.md.
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "rebuild_abi.h"
#include "libpk/PKCHandleBasedMemoryPool.h"
FABLE_STATIC_ASSERT(sizeof(PKCHandleBasedMemoryPool)==0x454);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,DefaultFailureHandler)==0x34);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,Handles)==0x43c);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,Name)==0x450);

int PKCHandleBasedMemoryPool::CanMoveResource(void*, long)
{
    return 1;
}
