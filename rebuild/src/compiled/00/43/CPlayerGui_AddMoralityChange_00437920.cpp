// CPlayerGui::AddRenownChange(long) -- store the change into the stat-updates drawer's LastRenownChange (through PDrawStatUpdates +0x1a8)
// Leaf: ?AddRenownChange@CPlayerGui@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437920, `mov eax,[ecx+1a8h] ; mov ecx,[esp+4] ; mov [eax+28h],ecx ; ret 4`. Names: Ego_r.pdb
//   0x0044A5C0 / FableWin.pdb 0x01A800E0 ?AddRenownChange@CPlayerGui@@QAEXJ@Z (engine/CPlayerGui.h HP18_DECLS); the Ego_r donor order
//   AddRenownChange 0x0044A5C0 (16 B), AddMoralityChange 0x0044A5D0 (16 B) matches retail 0x00437920 (+0x28) / 0x00437930 (+0x2c, landed).
// Layout: NPlayerGui::CDrawStatUpdates from engine/NPlayerGui_CDrawStatUpdates.h (LastRenownChange +0x28, pinned to the ctor 0x0064E0A1);
//   the store is FableWin.pdb's inline ?SetRenownChange@CDrawStatUpdates@NPlayerGui@@QAEXJ@Z.
// HP18 (2026-11-29, RHP16-2 / HP16's template, as the landed twin 0x00437930): was the flat stand-in T::Set(int) on a padded `struct T`.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPLAYERGUI_HP18_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES
#include "engine/NPlayerGui_CDrawStatUpdates.h"

void CPlayerGui::AddRenownChange(long change)
{
    PDrawStatUpdates->SetRenownChange(change);
}
