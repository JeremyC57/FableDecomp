// CStreamingFontDataBank::~CStreamingFontDataBank() -- closes the fonts, then the members and the bank file go
// Leaf: ??1CStreamingFontDataBank@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5F3A0, 126 bytes, ends with a jump to ~CBankFileAsync 0x009D6490; stores the class table 0x0129D5CC (RTTI name CStreamingFontDataBank).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Only caller: the deleting destructor 0x00A5FA30.
// Callees: CloseFonts 0x00A5F2F0, the delete function of the counted pointer, operator delete 0x00BFE9BC, ~CCharString 0x0099EAE0, free 0x00BFEA14.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CSTREAMINGFONTDATABANK
#include "fable_string.h"
#include "engine/CStreamingFontDataBank.h"


CStreamingFontDataBank::~CStreamingFontDataBank()
{
    CloseFonts();
}
