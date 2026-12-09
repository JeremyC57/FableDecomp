// CSalSw3DVoice::~CSalSw3DVoice() -- EH-framed destructor of the GameCODA software 3D voice: own vftable (0x012B8AE0), the renderer
//   m_pRender (+0x220) deleted through its virtual deleting destructor when present, the CSalSwBuffer member m_FrameBuffer (+0x1F0)
//   destroyed in line (vptr back to ??_7CCodaObjectBase@@6B@ 0x012B5868), then the base destructor ~CSalSwBaseVoice (0x00C3F490)
// Leaf: ??1CSalSw3DVoice@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C55130, 100 bytes (EH frame; unwind funclets 0x01216160 / 0x01216168).
// Retail references: the calls in ??_ECSalSw3DVoice 0x00C3F0ED and in the constructor-side cleanup 0x00C55663; the destructor
//   argument of the vector delete / new[] in CSalPlatform::CreateSwVoices 0x00C3F800 (which already binds this address under this name).
// Callees: ??1CSalSwBaseVoice@@UAE@XZ 0x00C3F490 (direct: CSalSwVoice has no destructor of its own,
//   FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR); the unwind funclets jump to the implicit ??1CSalSwVoice@@UAE@XZ 0x00C3F620 and to
//   ??1CSalSwBuffer@@UAE@XZ 0x00C3E4C0.
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The class is the one whose vftable 0x012B8AE0 the body stores: its
//   slots 1 / 5 / 22 / 25 / 26 / 27 are the landed CSalSw3DVoice selves (Create 0x00C556E0, Is3D, InitParams, MixReverbInput,
//   MixChannel, StartRunOut). GameCODA SDK 2.10 has ??1CSalSw3DVoice@@UAE@XZ with the same statements (delete m_pRender) but no C++ EH
//   frame. No PDB set names it. Was the stand-in ??1CLandscapeBackgroundTreeNode@@QAE@XZ (a propagated manifest label; Ego_r's
//   CLandscapeBackgroundTreeNode is another class).
// This translation unit also emits ??1CSalSwVoice@@UAE@XZ (retail 0x00C3F620: row 0x00C3F620 is this TU), the pick-any
//   ??_GCSalSw3DVoice / ??_7CSalSw3DVoice@@6B@ (retail's slot 0 is the vector form ??_E 0x00C3F0B0: row 0x00C3F0B0 adds the array new),
//   ??1CSalSwBuffer and the CCodaObjectBase pick-any copies (R-NFB19-2).
// Open (unit U2): the emitted ??_7CSalSw3DVoice@@6B@ is not bound to 0x012B8AE0 by this run: its slot 24 spells
//   ?Mix@CSalSw3DVoice@@UAEXAAVCSalSwBuffer@@I_N@Z where the landed self of 0x00C54F30 is still a stand-in.
// Model: engine/CSalSw3DVoice.h (shared header; existing opt-ins) on engine/CSalSwVoice.h (new opt-in above).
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
#define FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW3D_CREATE
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#include "engine/CSalSw3DVoice.h"
#include "engine/CSalRender.h"

CSalSw3DVoice::~CSalSw3DVoice()
{
    if (m_pRender)
        delete m_pRender;
}
