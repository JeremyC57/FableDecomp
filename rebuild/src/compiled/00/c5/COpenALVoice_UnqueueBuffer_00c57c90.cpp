// COpenALVoice::UnqueueBuffer() -- clear the OpenAL error state, unqueue the oldest processed buffer of the voice's source through the global OpenAL wrapper, then advance the buffer ring's read index (wrap at the buffer count) and drop the queued count
// Leaf: ?UnqueueBuffer@COpenALVoice@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57C90, length 193 bytes (+ int3 padding); `ret`, returns nothing.
// Callees (all through the global OpenAL wrapper g_AudioContext @ 0x0143BDB0, inlined accessors): alGetError (entry
// point +0xE0 = 0x0143BE90, "alGetError" @ 0x012B87E8) and alSourceUnqueueBuffers (+0x90 = 0x0143BE40,
// "alSourceUnqueueBuffers" @ 0x012B8EAC), each resolved on first use through CAudioContext::GetProcAddress 0x00C4D740
// when +0x104 (0x0143BEB4) is set, else through GetProcAddress (IAT 0x0143FE44) on the module at +4 (0x0143BDB4).
// Caller: 0x00C57D80 (alGetSourcei(source, AL_BUFFERS_PROCESSED) then this once per processed buffer, then a replay
// when the source stopped).
// Library: the GameCODA (Sensaura "CODA") OpenAL back end statically linked next to libpk (strings "C_ERR_CODACREATED",
// "/OpenAL32.dll", "/wrap_oal.dll"; no PDB/RTTI): class and member names are descriptive. The manifest label
// "CAudioSource_UnqueueProcessedBuffer" is close; the class follows its own +0x604.. buffer-ring fields.
// Layout of the voice (only what this row reads): the buffer-name array +0x604, the AL source name +0x608, the ring's
// buffer count +0x618, the queued count +0x61C and the read index +0x624.
// Shape: both accessors are the wrapper's inline lazy resolvers applied to the global instance (absolute member
// addresses); the call arguments (source, 1, &buffers[readIndex]) are evaluated before the inline body, so they sit in
// ebx/edi across the resolve, and GetProcAddress is hoisted into ebp once for both resolvers.
// Inferred: named resolved address (NF217, 2026-11-21, q12380) -- the SourceUnqueueBuffers resolver keeps the resolved entry point in a
//   named `void* proc` before the member store and calls through the member, the one spelling of landed 0x00C73050 CAudioSource::UpdateStream
//   (batches/2026-11-21_landing_auth3; AUTH3 measured this text on 0x00C57C90: pending/2026-11-21_auth3/00c73050/cons/), so the TU has one
//   spelling of CAudioContext::SourceUnqueueBuffers. The bytes do not tell it from the HEAD ternary here (same grade); 0x00C73050's do.
//   The other resolvers stay on the ternary.
// Model (NFB34 run q2): the platform object is ?g_OpenAL@@3VCSalOpenAL@@A through engine/CSalOpenAL.h (B's header, reached through
//   engine/CSalOpenALVoice.h, RN-NFB30-1); GetError and SourceUnqueueBuffers are its SDK header inlines, expanded in line. The
//   row-local stand-in binder CAudioContext / g_AudioContext named above is gone (it bound 0x00C4D740 as ?GetProcAddress@CAudioContext;
//   the header binds ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z). Existing opt-ins only; no header change. The buffer-name fields went
//   from unsigned long to unsigned int to match the header members (same bytes).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#include "engine/CSalOpenALVoice.h"

struct COpenALVoice {
    unsigned char  _pad0[0x604];
    unsigned int*  m_pBuffers;                           // +0x604 AL buffer names of the streaming ring
    unsigned int   m_source;                             // +0x608 AL source name
    unsigned char  _pad1[0xc];
    unsigned long  m_numBuffers;                         // +0x618
    long           m_queued;                             // +0x61c
    unsigned char  _pad2[4];
    unsigned long  m_readIndex;                          // +0x624 oldest queued buffer
    void UnqueueBuffer();
};

void COpenALVoice::UnqueueBuffer()
{
    g_OpenAL.GetError();
    g_OpenAL.SourceUnqueueBuffers(m_source, 1, &m_pBuffers[m_readIndex]);
    if (++m_readIndex == m_numBuffers)
        m_readIndex = 0;
    --m_queued;
}