// CSalSwBuffer::CSalSwBuffer() -- constructor of the GameCODA software sample buffer: its vftable (0x012B8FC4) and an empty buffer (no
//   memory, zero objects, object size, channels, cursors and valid count)
// Leaf: ??0CSalSwBuffer@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D0A0, 32 bytes, thiscall, returns `this`:
//   mov eax,ecx ; xor ecx,ecx ; mov dword ptr [eax],offset ??_7CSalSwBuffer@@6B@ ; mov [eax+4],ecx ; ... ; mov [eax+1Ch],ecx ; ret
// Retail callers: ??0CSalSwBaseVoice 0x00C5B1D8 (m_PlayBuffer), ??0CSalSw2DVoice 0x00C3F796 and ??0CSalSw3DVoice 0x00C55616
//   (m_FrameBuffer), the static initialisers 0x01224BE5 / 0x01224C05 (m_FormatBuffer / m_ProcessBuffer).
// Name: one-source (GameCODA SDK 2.10). CODAApi.lib Release SalSwBuffer.obj defines ??0CSalSwBuffer@@QAE@XZ as a 32-byte COMDAT of
//   the same 11 instructions (one relocation, ??_7CSalSwBuffer@@6B@), and reloc_bindings already binds the address under this name
//   (witness 0x01224BE0). No PDB set names it. Was the descriptive stand-in ??0CAudioRingBuffer@@QAE@XZ (NFB27 run u2a).
// Shape: one zero register for the seven members after the vftable store: a plain initialiser list; the inlined root constructor's
//   store of ??_7CCodaObjectBase@@6B@ is dropped by VC7.1 (the derived store overwrites it). The destructor is declared and not
//   defined here (the header default), so the vftable's ??_GCSalSwBuffer 0x00C5D0C0 calls ??1CSalSwBuffer 0x00C3E4C0 out of line,
//   as retail does; that deleting destructor is a thin row of this file.
#define FABLE_RETAIL_CSALSWBUFFER_STATIC_CTOR_PASS30   // declares the constructor
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR       // the root destructor is inline: the pick-any ??_GCCodaObjectBase this TU emits is retail's 0x00C3C840
#include "engine/CSalSwBuffer.h"

CSalSwBuffer::CSalSwBuffer()
    : m_pvBuffer(0), m_nObjects(0), m_cbObjectSize(0), m_nChannels(0), m_ReadCursor(0), m_WriteCursor(0), m_nValid(0)
{
}
