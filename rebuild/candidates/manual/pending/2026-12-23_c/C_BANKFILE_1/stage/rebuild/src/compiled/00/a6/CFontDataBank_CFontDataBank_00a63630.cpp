// CFontDataBank::CFontDataBank() and ~CFontDataBank() -- a font bank without a file; the destructor closes the fonts, then the members and the bank file go
// Leaf: ??0CFontDataBank@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A63630, 75 bytes (constructor) and 0x00A63680 (destructor); class tables 0x0129DA84 and 0x0129DA5C (StateBlock).
// Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Unit: the deleting destructor 0x00A63B30 has the destructor expanded, so both stood in one source file; the rows 0x00A63680 and 0x00A63B30 include this file.
// Callees: CBankFile's constructor 0x009CD480 and destructor 0x009CE180, CCharString's constructor 0x0099E4B0, operator= 0x0099EFE0 and destructor 0x0099EAE0,
//   CloseFonts 0x00A633A0, free 0x00BFEA14.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CFONTDATABANK
#include "fable_string.h"
#include "engine/CFontDataBank.h"

CFontDataBank::CFontDataBank()
{
    Filename = "";
}

CFontDataBank::~CFontDataBank()
{
    CloseFonts();
}
