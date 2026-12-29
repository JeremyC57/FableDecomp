// _Dest_val<allocator<pair<long,CMusicManager::CRegisteredMusicEntry>>,pair<long,CMusicManager::CRegisteredMusicEntry>>
// Retail bytes: e8ae0be5ff 8bc8 e9c7a5e4ff
//   call helper(pair*) -> eax        (call rel32)
//   mov ecx, eax                    (set up this for tailcall)
//   jmp realDtor                    (tailcall rel32, thiscall void(void) on ecx)
//
// This matches the standard MSVC7.1 STL shape for _Dest_val<_Ty>(allocator<_Ty>&, _Ty*):
// it forwards through a helper that resolves the actual sub-object needing
// non-trivial destruction (CRegisteredMusicEntry's payload member) and then
// tail-calls into that member's destructor with the resolved pointer as `this`.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Helper that returns (in eax) the pointer to the sub-object that actually
//   needs destruction. Modeled as a free function taking the pair* in ecx
//   (fastcall) so the call site matches "call rel32" with no argument setup.
//   Real destructor for the resolved sub-object; called via `this` in ecx,
//   tailcalled (no further work after it in our function, so codegen turns
//   the trailing call into a jmp).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/006224c0/respell/005bc6ed (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?CaptureBackBufferToTexture@CTCInventoryBase@NInventory@@QAEXXZ
// Size mode: 0x005BC6ED is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CAPTUREBACKBUFFER
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETTERS
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CUserProfileManager.h"

void NInventory::CTCInventoryBase::CaptureBackBufferToTexture()
{
    CUserProfileManager::Get().CaptureBackBufferForUIBackground();
}
