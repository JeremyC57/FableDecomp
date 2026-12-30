// CInstance::GetLoopCount() const -- the word at +0x178: the loops that are left, -1 for no end.
// Leaf: ?GetLoopCount@CInstance@@QBEJXZ
// Name: descriptive (libpk has no PDB or RTTI; GameCODA 2.10 SDK searched: no name). The word comes with every answer to a seek or a read request (0x00C38A91, 0x00C38AE5); Run
//   0x00C47F10 fills it from the stream, 0x00C628C0. It starts as LoopCount of LHA::CMusicPlayOptions (FableWin.pdb, Ego_r.pdb), which UseInstance 0x00C2D260 passes on, and
//   CPKDecompressedStream::Read 0x00C62790 counts it down at each rewind. Caller: CInstanceManager::GetCurrentInfo 0x00C2D420.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38870, 7 bytes.
#define FABLE_RETAIL_CINSTANCE_PLAYBACK
#include "libpk/CInstance.h"

long CInstance::GetLoopCount() const
{
    return m_loopCount;
}
