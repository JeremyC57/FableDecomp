// CFontDataBank::IsDiskFile(unsigned long, unsigned long) -- no entry of this kind of bank is a file on disk
// Leaf: ?IsDiskFile@CFontDataBank@@MAE_NKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A63AC0, 5 bytes; slot 17 of the class table 0x0129DA84.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CFONTDATABANK
#include "fable_string.h"
#include "engine/CFontDataBank.h"

bool CFontDataBank::IsDiskFile(unsigned long, unsigned long)
{
    return false;
}
