// CMemoryFile::DumpToFile() -- write the whole memory buffer out to the disk file of the same pathname
// Leaf: ?DumpToFile@CMemoryFile@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E9330, 88 bytes (+ int3 padding), thiscall, `ret`.
// Identity (probable): both PDBs carry ?DumpToFile@CMemoryFile@@QAEXXZ, the one CMemoryFile method that opens a CDiskFileWin32 on
//   its own Pathname and writes DataBuffer; it sits between the CMemoryFile vtable bodies 0x009E9220 (Read) and 0x009E9390 (Close).
// Callees: CDiskFileWin32(const CWideString&, FileAccessType, unsigned long) 0x0099AD80, CDiskFileWin32::Write 0x0099AA90, the
//   inlined ~CDiskFileWin32 (vtable 0x0122D06C, Close 0x0099A920, ~CWideString 0x0099B510, ~CBaseClassNonCopyable 0x0099A300).
// Shape: a scoped CDiskFileWin32 opened with this file's access type and flags 2, `Write(begin(), size(), 0)`.
// Layout: engine/CMemoryFile.h with FABLE_RETAIL_CMEMORYFILE (retail STLport layout).
// RTTI (ghidra_out/rtti_bases.tsv): CMemoryFile : CAFile : CBaseClassNonCopyable : CBaseClass, all single-inheritance at 0.
// CBaseClassNonCopyable's protected ctor 0x0099A2F0 (stores vtable 0x0129A7C4, PDB ??0CBaseClassNonCopyable@@IAE@XZ) and protected
// virtual dtor 0x0099A300 (PDB ??1CBaseClassNonCopyable@@MAE@XZ) are out of line; CAFile adds no vtable store of its own in any
// retail ctor/dtor (modelled __declspec(novtable), implicit inline dtor).
extern "C" void* __cdecl memmove(void* dest, const void* src, unsigned int count);   // 0x00BFEAE6
extern "C" void __cdecl free(void* block);                                          // 0x00BFEA14
class CWideStringData;
class CASuspendableProcess;
// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"

#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_MEMORY_FILE_LIFETIME_PASS33        // constructor and destructor declared only
#define FABLE_RETAIL_CMEMORYFILE_DUMPTOFILE
#include "engine/CMemoryFile.h"

void CMemoryFile::DumpToFile()
{
    CDiskFileWin32 file(Pathname, AccessType, 2);
    file.Write(DataBuffer.begin(), DataBuffer.size(), 0);
}