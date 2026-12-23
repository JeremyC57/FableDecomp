// CWADBank::GetDataFormatVersion @ 0x0050b450
// Leaf: ?GetDataFormatVersion@CWADBank@@MAEKXZ
// Retail bytes: b8 02 00 00 00 c3  =>  mov eax, 2 ; ret
// The override of CBankFile::GetDataFormatVersion for the level WAD (slot 8 of the vtable 0x012442DC): the constant data-format version 2.
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#include "engine/CWADBank.h"

unsigned long CWADBank::GetDataFormatVersion()
{
    return 2;
}
