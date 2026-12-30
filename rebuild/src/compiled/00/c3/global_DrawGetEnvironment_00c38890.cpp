// CInstance::GetLength() const -- the word at +0x170: the length of the stream in frames.
// Leaf: ?GetLength@CInstance@@QBEJXZ
// Name: descriptive (libpk has no PDB or RTTI; GameCODA 2.10 SDK searched: no name). The word is the last one of the answer to the open request (0x00C38A97), which Run 0x00C47F10
//   fills from slot 1 of the decoder, IAudioStream::GetLength. CSoundPlayer::GetEngineStatus 0x00C15D50 divides the position by it. Caller: CInstanceManager::GetCurrentInfo 0x00C2D420.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38890, 7 bytes.
#define FABLE_RETAIL_CINSTANCE_PLAYBACK
#include "libpk/CInstance.h"

long CInstance::GetLength() const
{
    return m_length;
}
