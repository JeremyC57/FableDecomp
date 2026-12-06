// std::vector<NUISystem::CComponent*>::erase(iterator) -- STLport single-element erase: shift the tail down over the erased slot (the
//   POD pointer copy, __copy_trivial) unless it was the last one, drop the finish pointer by one, return the position
// Leaf: ?erase@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEPAPAVCComponent@NUISystem@@PAPAV34@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00485468, length 35 bytes, `ret 4`, /Os (optimize("s")). Callees: STLport
//   __copy_trivial 0x00405BA0 (Ego_r / FableWin ?__copy_trivial@std@@YIPAXPBX0PAX@Z, __fastcall first/last in ecx/edx, the destination on
//   the stack; FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE).
// Identity (DEF22, PRIORITY def22 owner run for 0x0054E980): the retail callers are 0x0047E31D (CTCInGameMenu::SaveGame 0x0047E196),
//   0x0053B3DC / 0x0053B507 (NUISystem::CList::RemoveChild 0x0053B321), 0x00577A48 (CTCInventoryExperience::CloseInventoryInternalPC
//   0x005778CA) and 0x0057849A (~CTCInventoryExperience 0x0057846F); every one erases from a vector<NUISystem::CComponent*> (their landed
//   rows), and reloc_bindings binds this spelling here (witness 0x0057846F). One instantiation, no identical-code folding. Was the
//   stand-in `?erase@?$vector@PAX@std@@QAEPAPAXPAPAX@Z` (a row-local vector<void*> model); now an explicit instantiation of the shared
//   stlport/fable_containers.h vector<T>::erase(iterator) body.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace NUISystem { class CComponent; }
template NUISystem::CComponent** std::vector<NUISystem::CComponent*, std::allocator<NUISystem::CComponent*> >::erase(NUISystem::CComponent**);
