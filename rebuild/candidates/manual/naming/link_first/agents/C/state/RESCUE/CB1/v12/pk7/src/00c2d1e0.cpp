// CInstanceManager::SetScale(float scale) -- the scale of both instances
// Leaf: ?SetScale@CInstanceManager@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2D1E0, 48 bytes. Caller: CSoundPlayer::UpdateGain 0x00C15B90, with the gain of the music.
// Callee: CInstance::SetScale 0x00C38850, whose name this one takes. Descriptive (libpk has no PDB and no RTTI).
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?SetBanksUpdateStatus@CFontBankStateBlock@@QAEXJ@Z.
#include "libpk/CInstanceManager.h"

void CInstanceManager::SetScale(float scale)
{
    for (int i = 0; i < 2; ++i)
        m_instances[i].SetScale(scale);
}
