// CShaderDataBank::CShaderDataBank() and ~CShaderDataBank() -- an empty shader bank; the destructor closes the shaders, then the members and the bank file go
// Leaf: ??0CShaderDataBank@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A62020, 48 bytes (constructor) and 0x00A620D0, 51 bytes (destructor); class tables 0x0129D644 and 0x0129D630 (StateBlock).
// Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Unit: the deleting destructor 0x00A62860 has the destructor expanded, so both stood in one source file; the rows 0x00A620D0 and 0x00A62860 include this file.
// Callees: CBankFile's constructor 0x009CD480 and destructor 0x009CE180, CloseShaders 0x00A62050, free 0x00BFEA14.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSHADERBANKSTATEBLOCK
#define FABLE_RETAIL_CSHADERBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_CSHADERDATABANK_CTOR
#define FABLE_RETAIL_VT_CSHADERDATABANK
#include "fable_string.h"
#include "engine/CShaderDataBank.h"

CShaderDataBank::CShaderDataBank()
{
}

CShaderDataBank::~CShaderDataBank()
{
    CloseShaders();
}
