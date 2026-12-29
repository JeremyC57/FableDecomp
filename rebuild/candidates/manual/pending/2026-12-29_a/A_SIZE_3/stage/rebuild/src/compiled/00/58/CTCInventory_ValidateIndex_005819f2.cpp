// CTCInventory::GetQuickAccessIndexFromButtonIndex(long) const -- evaluates the main player's 8-byte-record count (a check whose result is dropped) and returns the index unchanged
// Leaf: ?GetQuickAccessIndexFromButtonIndex@CTCInventory@@QBEJJ@Z
// NF535 item 4 probe (2026-11-30; F532-10 pattern): the self respelled from the made-up ValidateIndex (in no PDB name set) to its own
//   class's PDB name ?GetQuickAccessIndexFromButtonIndex@CTCInventory@@QBEJJ@Z (const) (Ego_r.pdb + FableWin.pdb), the spelling the table binds at this address. Binder 0x00591B7F.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005819F2, 27 bytes.
// Callees: 0x00686D50 CTCBase::PeekPlayerManager (`return g_pGame->m_30;`, 0x013B8A1C), 0x00449960
// CPlayerManager::GetMainPlayer() const (`return GetPlayer(m_1c);`), 0x00445950 CGamePlayerInterface::GetNumberOfQuickAccessItemButtons (
// `(m_7c8 - m_7c4) >> 3`).
//
// The manifest label (a CPersistContextReadSection constructor) is propagated and wrong: the body
// never touches `this` (ecx is overwritten by the first call's result), takes one dword argument
// (`ret 4`) and returns it. Its only caller is CTCInventory::UpdateContextSensitiveItems
// (0x00591B7F), which passes an index found in a global table (-1 skips the call), and its
// neighbours are CTCInventory methods. The chain player manager -> main player -> +0xC object -> GetCount()
// is kept only because the callees are out of line: a range check whose comparison compiled away
// (the result is dropped), so the source calls the chain as a statement.
// NF94 (q11291): the +0xC object is CPlayer::PlayerInterface (engine/CPlayer.h) and 0x00445950 is Ego_r.pdb + FableWin.pdb
//   ?GetNumberOfQuickAccessItemButtons@CGamePlayerInterface@@QBEJXZ (engine/CGamePlayerInterface.h QUICKACCESSBUTTONS); the row-local
//   CItemList::GetCount / CPlayer models are replaced by the shared headers.
// Size mode: 0x005819F2 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_QUICKACCESSBUTTONS
#include "engine/CGamePlayerInterface.h"
#include "engine/CPlayer.h"

// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"

class CTCBase { protected:
    const CPlayerManager& PeekPlayerManager() const;   // 0x00686D50 (Ego_r.pdb CTCBase, protected)
};

class CTCInventory : public CTCBase { public:
    long GetQuickAccessIndexFromButtonIndex(long index) const;
};

long CTCInventory::GetQuickAccessIndexFromButtonIndex(long index) const
{
    PeekPlayerManager().GetMainPlayer().PlayerInterface->GetNumberOfQuickAccessItemButtons();
    return index;
}