// NGameText::CDataBank::Close() -- empties the text and group tables, then closes the bank file
// Leaf: ?Close@CDataBank@NGameText@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C8BF0, 16 bytes; slot 5 of the class table 0x0129B4D4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CloseTextAndGroups 0x009C8660, CBankFile::Close 0x009CE360 (a jump at the end).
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
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"

namespace NGameText {
void CDataBank::Close()
{
    CloseTextAndGroups();
    CBankFile::Close();
}
}
