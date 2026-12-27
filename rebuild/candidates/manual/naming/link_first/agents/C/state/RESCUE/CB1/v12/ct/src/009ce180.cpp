// CBankFile::~CBankFile() -- closes the bank, then destroys the members and the base class
// Leaf: ??1CBankFile@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CE180, 473 bytes; ends with a jump to ~CBaseClassNonCopyable 0x0099A300.
// Name: Ego_r.pdb and FableWin.pdb. The body stores the class table 0x0129B54C (RTTI name CBankFile).
// Shape: retail expands Close() (0x009CE360, its own row) at its one call, so the text calls CloseEntries 0x009CD850.
// Callees: ~CChecksumCacheFile 0x00A60CE0, ~CCharString 0x0099EAE0, ~CWideString 0x0099B510, ~CPackedUIntArray 0x00A62AC0, the tree's _M_erase 0x00579435,
//   free 0x00BFEA14, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CPACKEDUINTARRAY_DTOR
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA
#define FABLE_RETAIL_CBANKFILE_SYMBOLINDICES
#define FABLE_RETAIL_BANKFILE_INDEX_UPDATE_PASS26
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CBANKFILE_CLOSEENTRIES
#define FABLE_RETAIL_CBANKFILE_MEMBER_TYPES
#include "fable_string.h"
#include "engine/CBankFile.h"

CBankFile::~CBankFile()
{
    CloseEntries();
}

// Fidelity: scaffolding, not retail. The copies of the symbol trees' functions in this object are compiled for size, as their homes 0x005795C3 and 0x0057988C are.
#pragma optimize("s", on)
