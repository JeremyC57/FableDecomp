// CInstance::GetPosition() const -- the word at +0x174: the position in the stream, in frames.
// Leaf: ?GetPosition@CInstance@@QBEJXZ
// Name: descriptive (libpk has no PDB or RTTI; GameCODA 2.10 SDK searched: no name). The word comes with every answer to a seek or a read request (0x00C38A85, 0x00C38ADF); Run
//   0x00C47F10 fills it from the position of the stream, 0x00C62780. CSoundPlayer::GetEngineStatus 0x00C15D50 divides it by the length and gives the quotient out as `position`,
//   the name of LHA::CMusicSystem::GetEngineStatus in FableWin.pdb and Ego_r.pdb. Caller: CInstanceManager::GetCurrentInfo 0x00C2D420.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38880, 7 bytes.
#define FABLE_RETAIL_CINSTANCE_PLAYBACK
#include "libpk/CInstance.h"

long CInstance::GetPosition() const
{
    return m_position;
}
