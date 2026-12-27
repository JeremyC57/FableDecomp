// CStreamingFontDataBank::IsDiskFile(unsigned long, unsigned long) -- no entry of this kind of bank is a file on disk
// Leaf: ?IsDiskFile@CStreamingFontDataBank@@MAE_NKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5F9C0, 5 bytes; slot 17 of the class table 0x0129D5CC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CSTREAMINGFONTDATABANK
#include "fable_string.h"
#include "engine/CStreamingFontDataBank.h"

bool CStreamingFontDataBank::IsDiskFile(unsigned long, unsigned long)
{
    return false;
}
