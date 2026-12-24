// CMemoryFile::CMemoryFile(const CWideString& pathname, FileAccessType access, unsigned long flags) -- construct the base, the empty byte buffer and the empty pathname, then open the named file into memory
// Leaf: ??0CMemoryFile@@QAE@ABVCWideString@@W4FileAccessType@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E97B0, 61 bytes (+ int3 padding), thiscall, `ret 0Ch`.
// Identity (proven): the ctor stores CMemoryFile's vtable 0x0122E0FC (RTTI .?AVCMemoryFile@@) and then calls slot 1 (Open,
//   0x009E94A0) directly with its three arguments; both PDBs carry ??0CMemoryFile@@QAE@ABVCWideString@@W4FileAccessType@@K@Z.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, CWideString::CWideString 0x0099AED0, CMemoryFile::Open
//   0x009E94A0 (a virtual called from the ctor: bound statically).
// Shape: the base ctor out of line, then the vptr, the STLport vector's three zero stores (one xor'ed register; the pathname lea
//   scheduled before the last store) and the pathname ctor; Opened is left for Open. The 2026-10-14 hand57 park ("lea scheduled
//   after the zero stores") was graded on the QFE-4035 lane with an invented vector stand-in.
// Layout: engine/CMemoryFile.h, retail branch, on engine/CAFile.h: CMemoryFile : CAFile : CBaseClassNonCopyable : CBaseClass (RTTI, ghidra_out/rtti_bases.tsv).
//   FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33 declares the constructors and gives the inline destructor, so slot 0 is 0x004120C0 with it written out, as in retail.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33
#include "engine/CMemoryFile.h"

CMemoryFile::CMemoryFile(const CWideString& pathname, FileAccessType access, unsigned long flags)
{
    Open(pathname, access, flags);
}
