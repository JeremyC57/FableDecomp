// CThingComponentSet::TransferBinaryIn(CMemoryDataInputStream& is) -- read the entry count, resize the entry vector to it (new entries default), read the raw 9-byte entries over it and skip the end marker
// Leaf: ?TransferBinaryIn@CThingComponentSet@@QAEXAAVCMemoryDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008707A0, length 327 bytes (`ret 4`). The inverse of the landed
//   CThingComponentSet::TransferBinaryOut (0x008708F0: count, raw entries, end marker 0x01AB6CCE).
// Callees: CSmallVector<CThingComponentSet::CEntry, 8>::resize(long, const CEntry&) @ 0x00870370 (as landed 0x00870480;
//   manifest label names the CANavQuadTreeNode instantiation, propagated), CDataInputStream::ReadWithSrcChunkOverflow
//   @ 0x00993CA0 (when the current chunk runs out).
// Layout: Entries.Start +0, Entries.Size (signed char) +4, CEntry 9 bytes packed (Ego_r.pdb, as the landed siblings);
//   CMemoryDataInputStream position +4, chunk read pointer +0xC, bytes left in the chunk +0x14 (as landed 0x007AD7F0).
// Shape: the inlined stream Read (64-bit position range check, inline memcpy or the overflow call) three times; the count
//   is homed in the dead stream-argument slot, the end marker's value is never used (its copy is dropped); the byte count
//   of the entry read is tested `> 0` first. ReadSLONG and Read come from engine/CMemoryDataInputStream.h, GetAsCArray and GetByteSize from engine/CSmallVector.h.
// Naming (NF491 sr491): self ?TransferBinaryIn@CThingComponentSet@@QAEXPAVCMemoryDataInputStream@@@Z -> ?TransferBinaryIn@CThingComponentSet@@QAEXAAVCMemoryDataInputStream@@@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES
#define FABLE_RETAIL_CTHINGCOMPONENTSET_TRANSFERBINARYIN
#define FABLE_RETAIL_CSMALLVECTOR_PUSH_BACK
#define FABLE_RETAIL_CSMALLVECTOR_CARRAY
#include "engine/CMemoryDataInputStream.h"
#include "engine/CThingComponentSet.h"

inline CThingComponentSet::CEntry::CEntry() : DriverType(0), Override(false) { }

void CThingComponentSet::TransferBinaryIn(CMemoryDataInputStream& is)
{
    long count = is.ReadSLONG();
    Entries.resize(count, CEntry());
    is.Read(Entries.GetAsCArray(), Entries.GetByteSize());
    is.ReadSLONG();
}
