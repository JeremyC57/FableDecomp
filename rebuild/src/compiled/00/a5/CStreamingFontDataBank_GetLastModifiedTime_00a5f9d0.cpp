// CStreamingFontDataBank::GetLastModifiedTime(const CCharString&) -- entries of this bank have no date of their own: always the same one
// Leaf: ?GetLastModifiedTime@CStreamingFontDataBank@@MAE?AVCDateAndTime@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5F9D0, 32 bytes; slot 18 of the class table 0x0129D5CC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CDateAndTime::CDateAndTime 0x009E9A70.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CSTREAMINGFONTDATABANK
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#define FABLE_RETAIL_CDATEANDTIME_FIELDS_CTOR
#include "fable_string.h"
#include "engine/CStreamingFontDataBank.h"
#include "engine/CDateAndTime.h"

CDateAndTime CStreamingFontDataBank::GetLastModifiedTime(const CCharString&)
{
    return CDateAndTime(1, 1, 1, 1, 1, 0, 0);
}
