// CSalOpenALVoice::GetBufferID(CSalBuffer& rBuffer, unsigned int& ruiID) -- the OpenAL voice's buffer-name hook (vtable 0x012BEE40
// slot 19): hand back the buffer's AL name (its CSalOpenALBuffer's first id); always succeeds
// Leaf: ?GetBufferID@CSalOpenALVoice@@MAEHAAVCSalBuffer@@AAI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C724F0, 18 bytes, thiscall `ret 8` (`this` unused).
// Inferred: two header opt-ins the bytes require (mov ecx,[eax+30h] reads CSalBuffer::m_OALBuffer.m_uiBuffer[0] with no call):
//   CSalBuffer befriends CSalOpenALVoice (m_OALBuffer is private; precedent CCodaEAX.h VOICE_SET_PASS30) and
//   CSalOpenALBuffer::GetID() is inline `return m_uiBuffer[0];` (declared without a body in the SDK reconstruction).
//   Ruled out: an out-of-line GetID (retail has no call here).
// Name: GameCODA SDK header (one source): engine/CSalOpenALVoice.h QUEUE_CORE_PASS31 slot 19; vtable 0x012BEE40 = CSalOpenALVoice.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALBUFFER_OPENALVOICE_FRIEND
#define FABLE_RETAIL_CSALOPENALBUFFER_GETID_INLINE
#include "engine/CSalOpenALVoice.h"
#include "engine/CSalBuffer.h"

int CSalOpenALVoice::GetBufferID(CSalBuffer& rBuffer, unsigned int& ruiID)
{
    ruiID = rBuffer.m_OALBuffer.GetID();
    return 0;
}