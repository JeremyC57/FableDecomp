// CSalSwBaseVoice::GetPlayCursor() const -- slot 13 of the GameCODA software voice vtables: the play buffer's read position in bytes,
//   plus the buffer's loop start when the play buffer is not the source buffer's own data; 0 without a buffer
// Leaf: ?GetPlayCursor@CSalSwBaseVoice@@UBEIXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F510, 62 bytes, thiscall, plain `ret`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSwBaseVoice.obj defines ?GetPlayCursor@CSalSwBaseVoice@@UBEIXZ; public virtual
//   const, declared before SetPlayCursor = retail's slot 13 / 14 pair). One source: descriptive_names basis one-source:gamecoda-sdk.
//   Was the placeholder-class stand-in ?GetDataSize@CVtable_012b5c60@@QAEJXZ (NFB22 run cur, SalSw wave step 04).
// Identity: slot 13 (+0x34) of the software voice vtables 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 / 0x012B8AE0 (the four data references);
//   no code reference.
// Model: `this` is engine/CSalSwBaseVoice.h: m_pcBuffer +0x0C, m_PlayBuffer +0xB4 (buffer +0xB8, object size +0xC0, read cursor +0xC8).
// Callee: 0x00C3C4A0 (returns the buffer object + 0x10, its description), still on the landed stand-in spelling
//   ?GetDescriptor@COwner@@QAEPAUCDescriptor@@XZ this row binds (the address has four spellings, its own cut); called once for the data
//   pointer compare and again for the loop start.
// Shape: the null test is the outer `if (buffer) { ... return size; } return 0;`; the play buffer pointer and the product are taken into
//   locals before the first call.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALSWBUFFER_CURSOR_PORT30
#include "engine/CSalSwBaseVoice.h"

struct CDescriptor {                                    // landed stand-in view of the buffer description (_CBUFFERDESC)
    unsigned char _pad00[0x10];
    long          m_extraSize;                          // +0x10 loop start, bytes
    unsigned char _pad14[4];
    void*         m_key;                                // +0x18 data pointer
};
struct COwner {                                         // landed stand-in spelling of the buffer for the 0x00C3C4A0 call
    CDescriptor*  GetDescriptor();                      // 0x00C3C4A0 (returns this + 0x10)
};

unsigned int CSalSwBaseVoice::GetPlayCursor() const
{
    if (m_pcBuffer) {
        void* pvPlay = m_PlayBuffer.GetBuffer();
        unsigned int cbCursor = m_PlayBuffer.GetReadPos() * m_PlayBuffer.GetObjectSize();
        if (pvPlay != reinterpret_cast<COwner*>(const_cast<CSalBuffer*>(m_pcBuffer))->GetDescriptor()->m_key)
            cbCursor += reinterpret_cast<COwner*>(const_cast<CSalBuffer*>(m_pcBuffer))->GetDescriptor()->m_extraSize;
        return cbCursor;
    }
    return 0;
}
