// CSalSw2DVoice::InitPlay() -- slot 17 of the 2D software voice vtable: the base InitPlay, then create the voice's frame buffer over the
//   16-byte-aligned static frame storage (0x80 objects of 2 bytes, the buffer's channel count) and make it the mix buffer
// Leaf: ?InitPlay@CSalSw2DVoice@@MAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5C290, 55 bytes, thiscall.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSw2DVoice.obj defines ?InitPlay@CSalSw2DVoice@@MAEXXZ, protected virtual). One
//   source: descriptive_names basis one-source:gamecoda-sdk. Body comparison (NFB23 evidence/SDKCMP.txt): the SDK COMDAT has the same 55
//   bytes and instruction sequence (call CSalSwBaseVoice::InitPlay, Create on m_FrameBuffer over (m_asFrameBuffer + 15) & ~15, store
//   m_pMixBuffer); 3 instructions differ in a displacement only (nChannels +0x5C v SDK +0x54, m_FrameBuffer +0x1F0 v +0x168,
//   m_pMixBuffer +0xD8 v +0xD0). Was the stand-in ?OpenScratchStream@CAudioDevice_00c5c290@@QAEXXZ (F-NFB22-2; NFB23 run create).
// Identity: slot 17 (+0x44) of the vtable 0x012B5D70 (its one data reference), the vtable the constructor 0x00C3F760 stores, which the
//   landed CSalPlatform create row 0x00C3F800 binds as ??0CSalSw2DVoice@@QAE@XZ; no code reference, no binding as a target.
// Model: `this` is engine/CSalSw2DVoice.h (opt-in FABLE_RETAIL_CSALSW2D_INITPLAY for the override and the static): m_BufferDesc +0x58,
//   m_pMixBuffer +0xD8, m_FrameBuffer +0x1F0; the static storage is 0x0143BFA8 (was bound as ?g_audioScratch@@3PAEA by this row alone).
// Shape: VC7.1 folds the +15 into the relocation addend (`mov ecx, offset m_asFrameBuffer+0Fh ; and ecx,0FFFFFFF0h`).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSWBUFFER_CREATE
#define FABLE_RETAIL_CSALSW2D_INITPLAY
#include "engine/CSalSw2DVoice.h"

void CSalSw2DVoice::InitPlay()
{
    CSalSwBaseVoice::InitPlay();
    m_FrameBuffer.Create((void*)(((unsigned int)m_asFrameBuffer + 15) & ~15u), 0x80, 2, m_BufferDesc.nChannels, 0, 0);
    m_pMixBuffer = &m_FrameBuffer;
}
