// CSalSwBaseVoice::Release() -- vftable slot 2 of the GameCODA software voice (0x012B5C60): release the play buffer (+0xB4), drop the
//   current buffer (m_pcBuffer, +0x0C), then the CSalBaseVoice base Release marks the voice released
// Leaf: ?Release@CSalSwBaseVoice@@UAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5A1F0, 29 bytes, thiscall, plain `ret` (tail `jmp` to the base slot).
// Retail references: slot 2 of the software voice vftables 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 / 0x012B8AE0 and the call in
//   ~CSalSwBaseVoice 0x00C3F4C7.
// Callees: ?Release@CSalSwBuffer@@QAEXXZ 0x00C5CE40 on m_PlayBuffer, ?Release@CSalBaseVoice@@UAEXXZ 0x00C59710 (`pop esi ; jmp`).
// Name: best-evidence, one-source:gamecoda-sdk. GameCODA SDK 2.10 CODAApi.lib Release SalSwBaseVoice.obj defines
//   ?Release@CSalSwBaseVoice@@UAEXXZ as a 29-byte COMDAT of the same 8 instructions; the one difference is the m_PlayBuffer displacement
//   (the native fork's layout). No PDB set names it. Was the descriptive stand-in ?Stop@CSoftwareVoice@@UAEXXZ (bound as
//   ?Stop@CVtable_012b5c60@@UAEXXZ by the stand-in destructor).
// Model: engine/CSalSwBaseVoice.h (shared header). The first two statements are the SDK's inline ReleasePlayBuffer(), written out.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#include "engine/CSalSwBaseVoice.h"

void CSalSwBaseVoice::Release()
{
    m_PlayBuffer.Release();
    m_pcBuffer = 0;
    CSalBaseVoice::Release();
}
