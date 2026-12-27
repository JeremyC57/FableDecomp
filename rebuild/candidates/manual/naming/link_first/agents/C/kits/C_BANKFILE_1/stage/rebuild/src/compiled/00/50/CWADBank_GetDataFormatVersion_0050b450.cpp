// CWADBank::GetDataFormatVersion() -- the version number of this kind of bank
// Leaf: ?GetDataFormatVersion@CWADBank@@MAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0050B450, 6 bytes; slot 8 of the class table 0x012442DC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#include "fable_string.h"
#include "engine/CWADBank.h"

unsigned long CWADBank::GetDataFormatVersion()
{
    return 2;
}
