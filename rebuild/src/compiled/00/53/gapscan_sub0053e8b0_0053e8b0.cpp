// NUISystem::CMenuEntry::GetActions() -- the entry's action list (PActions, +0x1A4)
// Leaf: ?GetActions@CMenuEntry@NUISystem@@UAEPAV?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053E8B0, 7 bytes: `mov eax,[ecx+1A4h] ; ret`. Slot 154 of ??_7CMenuEntry@NUISystem@@6B@ (0x0124662C;
//   rtti-vtables-full: this address in that one slot only); CList::RestoreState 0x00536C64 calls it as `call [ebx+268h]`.
// Names: Ego_r.pdb (release\ui_menu_entry.obj 35, 7 bytes, in the deferred inline block after ~CMenuEntry, as IsClickable 0x0053E8A0) +
//   FableWin.pdb. Was ?Get@T@@QAEHXZ (a row-local `struct T { char pad[0x1a4]; int field; }` model, catalog vfunc_154); now the shared
//   header engine/NUISystem_CMenuEntry.h (FABLE_RETAIL_CMENUENTRY_GETACTIONS, landing def29_rs; no header change). Defined out of line,
//   as the landed IsClickable row 0x0053E8A0.
#define FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#define FABLE_RETAIL_CMENUENTRY_ACTIONLISTS
#define FABLE_RETAIL_CMENUENTRY_GETACTIONS
#include "engine/NUISystem_CMenuEntry.h"
namespace NUISystem {
std::list<CCountedPointer<CAction> >* CMenuEntry::GetActions() { return PActions; }
}
