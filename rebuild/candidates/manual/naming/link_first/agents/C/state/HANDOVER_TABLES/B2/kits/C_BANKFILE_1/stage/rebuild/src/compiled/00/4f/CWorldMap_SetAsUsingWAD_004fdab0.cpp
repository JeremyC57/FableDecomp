// CWorldMap::SetAsUsingWAD(const CWideString& wad_name) -- opens the bank file of the levels; an empty name, or a file that does not open, means single files
// Leaf: ?SetAsUsingWAD@CWorldMap@@QAEXABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FDAB0, 269 bytes. Called from CWorld::Load 0x004A1840.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The object of 0x004FDAB0 stores the class table 0x012442DC (RTTI name CWADBank).
// Callees: wcscmp 0x00BFE94C, __char_traits_base<..>::compare 0x00403C60, operator new 0x00BFEA1A, CBankFileAsync's constructor 0x009D5F80 (CWADBank's is compiler-made and
//   expanded), CCountedPointer<CWADBank>::Reset 0x0050F2B0, slot 3 of the class table (OpenFileReadOnly), operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_DATA_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ_STLP_INLINE
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_WORLDLOAD
#include "fable_string.h"
#include "engine/CWADBank.h"
#include "engine/CWorldMap.h"

void CWorldMap::SetAsUsingWAD(const CWideString& wad_name)
{
    if (wad_name == L"") {
        UseLevelWADBank = false;
        LevelWADBank.Reset(0);
        return;
    }
    UseLevelWADBank = true;
    LevelWADBank.Reset(new CWADBank);
    if (!LevelWADBank->OpenFileReadOnly(wad_name, 0x102)) {
        UseLevelWADBank = false;
        LevelWADBank.Reset(0);
    }
}
