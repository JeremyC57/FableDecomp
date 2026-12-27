// CStreamingFontDataBank::CStreamingFontDataBank() -- a streaming font bank without a file
// Leaf: ??0CStreamingFontDataBank@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5F290, 89 bytes; class tables 0x0129D5CC and 0x0129D594 (StateBlock).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBankFileAsync's constructor 0x009D5F80, CCharString's constructor 0x0099E4B0 and operator= 0x0099EFE0.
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

CStreamingFontDataBank::CStreamingFontDataBank()
{
    Filename = "";
}
