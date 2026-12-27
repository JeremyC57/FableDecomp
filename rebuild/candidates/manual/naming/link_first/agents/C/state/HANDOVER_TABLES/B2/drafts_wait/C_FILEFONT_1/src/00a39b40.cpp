// CWADFile::CWADFile(CWADBank&) -- a file of the bank that is not open yet
// Leaf: ??0CWADFile@@QAE@AAVCWADBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A39B40, 35 bytes; class table 0x0129CF8C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The bank is kept as a pointer to its base class CBankFileAsync at the same address.
// Unit: one file has the class in both PDB builds (lib_wad_file.obj). Here stand 0x00A39B40, the copy constructor 0x00A39B70, GetPosition 0x00A39C10, Clone 0x00A39C80,
//   the constructor that opens 0x00A39D80 and Open 0x00A39DC0; their rows and the deleting destructor 0x00A39DF0 include this file. Clone and Open show it: Clone
//   expands the copy constructor, and the constructor 0x00A39D80 calls InternalOpen 0x00A39CC0 at once, because it expands Open.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_CWADFILE
#define FABLE_RETAIL_CWADFILE_CTORS
#include "engine/CWADBank.h"
#include "engine/CWADFile.h"

// 0x00A39B40
CWADFile::CWADFile(CWADBank& bank) : Bank(&bank), Index(0), FilePos(0)
{
}

// 0x00A39B70
CWADFile::CWADFile(const CWADFile& other) : Bank(other.Bank), Index(other.Index), FilePos(other.FilePos)
{
}

// 0x00A39C80
CAFile* CWADFile::Clone() const
{
    return new CWADFile(*this);
}

// 0x00A39D80
CWADFile::CWADFile(CWADBank& bank, const CWideString& name, FileAccessType access, unsigned long flags) : Bank(&bank), Index(0), FilePos(0)
{
    Open(name, access, flags);
}

// 0x00A39DC0
void CWADFile::Open(const CWideString& name, FileAccessType access, unsigned long flags)
{
    InternalOpen(name, access, flags);
}

// 0x00A39C10
long CWADFile::GetPosition() const
{
    return FilePos;
}
