// CInstance::Setup(files, name, mode, amount, loopCount, segment, gain, time) -- starts a file on this instance: the volume at 0, then on its way to `gain` within `time`; the open and
//   the seek request to the decoder; length, loop count and position at -1; state 1
// Leaf: ?Setup@CInstance@@QAEXPAVPKCFileManager@@PBGJMJABUPKCBufferedReaderParams@@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38CD0, 135 bytes (+ int3 padding), thiscall, `ret 20h` (eight dword arguments).
// Name: descriptive (libpk has no PDB or RTTI). The class is CInstance: the only caller, CInstanceManager::UseInstance 0x00C2D260, calls it at 0x00C2D299 on m_instances[index]
//   and passes the manager's file manager, the text of the request's name, SeekType, SeekOffset and LoopCount, the manager's reader parameters, BalanceGain and FadeIn.
// Parameter types: file manager, wide text and reader parameters go on to RequestOpen 0x00C484B0; `mode`, `amount` and `loopCount` to RequestSeek 0x00C48300; `gain` and `time` to
//   CInterpolatedFloat::SetTarget 0x00C3A950, which takes floats. The names of the first and the last two are those of the members they come from.
// Shape: the two SetTarget calls share `lea edi`; edi then holds the decoder for both requests; the -1 chain stores the rightmost target first (+0x174, +0x178, +0x170).
#define FABLE_RETAIL_CINSTANCE_PLAYBACK
#include "libpk/CInstance.h"

void CInstance::Setup(PKCFileManager* files, const unsigned short* name, long mode, float amount, long loopCount, const PKCBufferedReaderParams& segment, float gain, float time)
{
    m_138.SetTarget(0.0f, 0.0f);
    m_138.SetTarget(gain, time);
    m_registry.RequestOpen(files, name, segment, reinterpret_cast<CDecoderOpenReplyMailbox*>(&m_94.m_entry));
    m_registry.RequestSeek(mode, amount, loopCount, reinterpret_cast<CDecoderSeekReplyMailbox*>(&m_2c.m_entry));
    m_length = m_loopCount = m_position = -1;
    m_state = 1;
}
