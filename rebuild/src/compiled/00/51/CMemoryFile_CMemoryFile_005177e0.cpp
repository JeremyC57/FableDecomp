// CMemoryFile::CMemoryFile() -- an empty memory file that is not open
// Leaf: ??0CMemoryFile@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005177E0, thiscall; stores the class table 0x0122E0FC (RTTI: CMemoryFile : CAFile : CBaseClassNonCopyable : CBaseClass).
// Names: FableWin.pdb and Ego_d.pdb. Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, CWideString::CWideString 0x0099AED0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33          // the deleting destructor 0x004120C0 has the destructor expanded
#include "fable_string.h"
#include "engine/CMemoryFile.h"

namespace {   // Fidelity: scaffolding, not retail (never called): makes VC7.1 write the constructor, which is inline in the class
struct TwoFiles { CMemoryFile First[2]; };
void MakeTwo() { new TwoFiles; }
}
