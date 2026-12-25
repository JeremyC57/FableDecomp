// CMemoryFile::CMemoryFile() -- default constructor over the CBaseClass root: own vtable, the DataBuffer array zeroed (retail 12-byte CArray), Opened false, then the Pathname CWideString
// Leaf: ??0CMemoryFile@@QAE@XZ
// Pick-any: ??1CAFile@@UAE@XZ (~CAFile (0x0099A300)) is emitted here but not referenced; the copy is the one the landed 0x00412020 emits (PK_DEBT).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005177E0, length 40 bytes (the oracle row carries 8 bytes of int3 padding).
// Callees: CBaseClass::CBaseClass @ 0x0099A2F0, CWideString::CWideString() @ 0x0099AED0. This class's vtable is 0x0122E0FC (rtti-vtables.tsv:
// CMemoryFile); the manifest label "CEntitySoundDef::CEntitySoundDef" is propagated. PDB layout (CMemoryFile, 40 bytes): AccessType +4,
// Position +8, Length +0xc (left for Open), DataBuffer +0x10 (16-byte PDB CArray = 12 bytes retail), Opened +0x20 -> +0x1c retail,
// Pathname +0x24 -> +0x20 retail. The engine header (CMemoryFile.h) carries the PDB offsets, so the retail layout is modelled locally.
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_MEMFILE_DEFAULT_PASS33
#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33
#include "fable_string.h"
#include "engine/CMemoryFile.h"

CMemoryFile::CMemoryFile()
    : Opened(false)
{
}
