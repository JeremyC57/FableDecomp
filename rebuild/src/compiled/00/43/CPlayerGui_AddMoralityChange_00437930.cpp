// CPlayerGui::AddMoralityChange() -- store the change into the stat-updates drawer's LastMoralityChange (through PDrawStatUpdates +0x1a8)
// Leaf: ?AddMoralityChange@CPlayerGui@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437930, `mov ecx,[ecx+1a8h]`, store at +0x2c, `ret 4`. Names: Ego_r.pdb 0x0044A5D0 / FableWin.pdb
//   0x01A80130 ?AddMoralityChange@CPlayerGui@@QAEXJ@Z (engine/CPlayerGui.h HP16_DECLS); the Ego_r donor order AddRenownChange 0x0044A5C0,
//   AddMoralityChange 0x0044A5D0 matches retail 0x00437920 (+0x28) / 0x00437930 (+0x2c).
// Layout: NPlayerGui::CDrawStatUpdates (Ego_r.pdb, struct_layouts_egor.tsv: CDrawBase, LastRenownChange, LastMoralityChange, Initialised,
//   PreviousStats); retail offsets 4 lower than Ego_r's (CDrawBase is 0x28 in retail, engine/NPlayerGui_CDrawBase.h), so
//   LastMoralityChange is +0x2c, as the landed ctor 0x0064E0A1 stores it. HP17: the class from engine/NPlayerGui_CDrawStatUpdates.h;
//   the store is FableWin.pdb's inline ?SetMoralityChange@CDrawStatUpdates@NPlayerGui@@QAEXJ@Z.
// HP16 (2026-11-29, HP14 item 3 sub-shapes): was the flat stand-in T::Set(int); the class from engine/CPlayerGui.h (_MEMBERS).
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
#define FABLE_RETAIL_CPLAYERGUI_HP16_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES               // HP17 (RHP16-2): the class from its shared header
#include "engine/NPlayerGui_CDrawStatUpdates.h"

void CPlayerGui::AddMoralityChange(long change)
{
    PDrawStatUpdates->SetMoralityChange(change);
}
