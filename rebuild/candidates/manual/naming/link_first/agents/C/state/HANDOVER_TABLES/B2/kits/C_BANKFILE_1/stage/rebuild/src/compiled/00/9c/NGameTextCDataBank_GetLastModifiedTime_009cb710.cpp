// NGameText::CDataBank::GetLastModifiedTime(const CCharString&) -- entries of this bank have no date of their own: always the same one
// Leaf: ?GetLastModifiedTime@CDataBank@NGameText@@MAE?AVCDateAndTime@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CB710, 32 bytes; slot 18 of the class table 0x0129B4D4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CDateAndTime::CDateAndTime 0x009E9A70.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_NGAMETEXT_CDATABANK_NOTIFYENTRYADDED
#define FABLE_RETAIL_VT_NGAMETEXT_CDATABANK
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#define FABLE_RETAIL_CDATEANDTIME_FIELDS_CTOR
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CDateAndTime.h"

namespace NGameText {
CDateAndTime CDataBank::GetLastModifiedTime(const CCharString&)
{
    return CDateAndTime(1, 1, 1, 1, 1, 0, 0);
}
}
