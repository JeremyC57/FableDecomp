// CSalSwBaseVoice::~CSalSwBaseVoice() -- the GameCODA software voice's destructor: own vftable; unless the released bit (bit 31 of
//   m_ffParams, +0x2C) is set its own Release() runs (called directly); the CSalSwBuffer member m_PlayBuffer (+0xB4) is destroyed in
//   line (vptr back to ??_7CCodaObjectBase@@6B@); then the CSalBaseVoice base destructor
// Leaf: ??1CSalSwBaseVoice@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F490, 101 bytes (EH frame; FuncInfo 0x0136F420, unwind funclets 0x01215200 /
//   0x01215208).
// Callees: ?Release@CSalSwBaseVoice@@UAEXXZ 0x00C5A1F0, ??1CSalBaseVoice@@UAE@XZ 0x00C3F3D0.
// Retail references: the call in ??_GCSalSwBaseVoice 0x00C3F5A0, the `jmp` forwarders 0x00C3F620 / 0x00C3F63A (derived destructors)
//   and the base-destructor call of the 3D voice destructor 0x00C5517F.
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The class is the one whose vftable 0x012B5C60 the body stores (28
//   slots, every one a landed CSalSwBaseVoice / CSalBaseVoice / CSalVoice self). GameCODA SDK 2.10 CODAApi.lib Release carries
//   ??1CSalSwBaseVoice@@UAE@XZ (SalPlatform.obj, 70 bytes) with the same statements but no C++ EH frame, and with the base destructor
//   expanded in line. No PDB set names it. Was ??1CVtable_012b5c60@@UAE@XZ.
// Shape: release test in line, as in ~CSalBaseVoice 0x00C3F3D0 (R-NFB24-3). ~CSalSwBuffer is the inline empty member
//   (FABLE_RETAIL_CSALSWBUFFER_INLINE_DTOR with FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR): 0x00C3F4D2 stores 0x012B5868 at +0xB4.
// This translation unit also emits the pick-any ??_GCSalSwBaseVoice@@UAEPAXI@Z (retail 0x00C3F5A0), ??_7CSalSwBaseVoice@@6B@
//   (0x012B5C60), ??1CSalSwBuffer@@UAE@XZ (retail's kept copy 0x00C3E4C0; unwind funclet 0x01215208 jumps to it) and the
//   CCodaObjectBase pick-any copies (R-NFB19-2: symeq T3 debt, no new self).
// Model: engine/CSalSwBaseVoice.h (shared header; opt-ins below).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSWBUFFER_INLINE_DTOR
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#include "engine/CSalSwBaseVoice.h"

CSalSwBaseVoice::~CSalSwBaseVoice()
{
    if ((unsigned char)~(m_ffParams >> 31) & 1)
        Release();
}
