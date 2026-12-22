// CMemoryFile::~CMemoryFile() -- close the file, then the members and the base (Ego_r.pdb)
// Leaf: ??1CMemoryFile@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00412020.
// Identity: stores the vftable 0x0122E0FC (RTTI .?AVCMemoryFile@@), calls CMemoryFile::Close 0x009E9390, destroys Pathname (+0x20) with
//   ~CWideString 0x0099B510, frees DataBuffer (+0x10), and ends in ~CBaseClassNonCopyable 0x0099A300.
// Pick-any: ??1CAFile@@UAE@XZ, unreferenced, the copy of 0x00401F30 (a jump to ~CBaseClassNonCopyable); PK_DEBT.tsv books it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CMEMORYFILE
#include "fable_string.h"
#include "engine/CMemoryFile.h"

#pragma inline_depth(0)
namespace {
// Fidelity: scaffolding, not retail: calls the class's inline destructor, so that this file emits it as a pick-any copy, as every other unit does.
void DestroyCMemoryFile(CMemoryFile* object)
{
    object->CMemoryFile::~CMemoryFile();
}
}
#pragma inline_depth()
