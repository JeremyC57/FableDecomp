// CSalPlatform::CreateSw2DVoice() -- slot 6 of the CSalPlatform vftable 0x012B5BC0: `new CSalSw2DVoice` (0x250 bytes through the inline
//   CCodaObjectBase operator new = CodaMalloc 0x00C3C360, constructor 0x00C3F760); EH-framed so a throwing constructor frees the block
// Leaf: ?CreateSw2DVoice@CSalPlatform@@MAEPAVCSalVoice@@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F970, oracle length 89 bytes.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalPlatform.obj
//   ?CreateSw2DVoice@CSalPlatform@@MAEPAVCSalVoice@@XZ (strong / nodup, 52 bytes without an EH frame; retail is the /EHsc build; protected
//   virtual: M). Was the stand-in factory ?Create_CAIStateGroupBase_00c3f970@@YAPAUCAIStateGroupBase_00c3f970@@XZ (NFB27 had already ported
//   the body onto engine/CSalSw2DVoice.h; the stand-in return type and its reinterpret_cast leave with it).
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
#define FABLE_RETAIL_CSALSWBUFFER_STATIC_CTOR_PASS30
#define FABLE_RETAIL_CSALSWBASEVOICE_CTOR
#define FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW2D_INITPLAY
#define FABLE_RETAIL_CSALSW2D_CREATE
#define FABLE_RETAIL_CSALSW2D_INITPARAMS
#define FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#include "engine/CSalSw2DVoice.h"
#include "engine/CSalPlatform.h"

CSalVoice* CSalPlatform::CreateSw2DVoice()
{
    return new CSalSw2DVoice;
}
