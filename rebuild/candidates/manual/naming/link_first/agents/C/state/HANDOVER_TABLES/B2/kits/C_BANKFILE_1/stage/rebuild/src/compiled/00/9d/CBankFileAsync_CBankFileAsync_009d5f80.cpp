// CBankFileAsync::CBankFileAsync() -- a bank file without a thread file, memory pool or failure handler
// Leaf: ??0CBankFileAsync@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D5F80, 224 bytes; stores the class table 0x0129B8D4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBankFile's constructor 0x009CD480, malloc 0x00BFEA0E (head nodes of the two sets and the list), InitializeCriticalSection.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANK_DISCARD_PASS33
#include "fable_string.h"
#include "engine/CBankFileAsync.h"

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* section);

CBankFileAsync::CBankFileAsync()
{
    NonCached = false;
    DisableAsync = false;
    LastRestartingData = 0;
    InitializeCriticalSection(&CriticalSection);
}
