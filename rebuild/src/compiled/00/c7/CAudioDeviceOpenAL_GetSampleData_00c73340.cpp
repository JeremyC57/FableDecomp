// CSalOpenAL2DVoice::GetBufferID(CSalBuffer& rBuffer, unsigned int& ruiID) -- the OpenAL 2D voice's buffer-name hook: the buffer's
//   stereo AL name (a mono buffer is duplicated to stereo on first use)
// Leaf: ?GetBufferID@CSalOpenAL2DVoice@@MAEHAAVCSalBuffer@@AAI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C73340, 62 bytes, thiscall `ret 8` (`this` unused). Callee: ?MakeStereoBuffer@CSalOpenALBuffer
//   0x00C4DE00 (0x00C7336C). Only retail reference: slot 19 of ??_7CSalOpenAL2DVoice@@6B@ 0x012B8D48 (0x012B8D94).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL2DVoice.obj ?GetBufferID@CSalOpenAL2DVoice@@MAEHAAVCSalBuffer@@AAI@Z:
//   62 bytes, the same 23 instructions (sdkcmp2: 0 structural, 0 layout differences), calling ?MakeStereoBuffer@CSalOpenALBuffer@@AAEHXZ as
//   retail does (0x00C4DE00 is landed under that self). It is the 2D class's one override (run oal23). No PDB set names it. Was the
//   libpk-style stand-in ?GetSampleData@CAudioDeviceOpenAL@@UAEJPAUCAudioSample@@PAPAX@Z (NFB28 run oal2d_gb).
// Body: the SDK object carries the two inline members it expands as COMDATs (?GetOpenALBuffer@CSalBuffer, ?GetStereoID@CSalOpenALBuffer);
//   this translation unit emits the same pair, and ?GetStereoID@CSalOpenALBuffer is retail 0x00C732F0 (a thin row of this file).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALOPENAL2DVOICE_GETBUFFERID
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALBUFFER_GETOPENALBUFFER
#define FABLE_RETAIL_CSALOPENALBUFFER_GETSTEREOID_INLINE
#include "engine/CSalOpenAL2DVoice.h"
#include "engine/CSalBuffer.h"

int CSalOpenAL2DVoice::GetBufferID(CSalBuffer& rBuffer, unsigned int& ruiID)
{
    return rBuffer.GetOpenALBuffer().GetStereoID(ruiID);
}
