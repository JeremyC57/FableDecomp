// CWoundMorphs::TransferBinaryIn(CMemoryDataInputStream& stream) -- reads the entry count, resizes the morph map's vector, reads all the (location, entry) pairs as one block, re-sorts the map if it was dirty, then skips a trailing 4-byte field
// Leaf: ?TransferBinaryIn@CWoundMorphs@@QAEXAAVCMemoryDataInputStream@@@Z
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ?TransferBinaryIn@CWoundMorphs@@QAEXPAVCMemoryDataInputStream@@@Z respelled to the PDB spelling ?TransferBinaryIn@CWoundMorphs@@QAEXAAVCMemoryDataInputStream@@@Z (the one the
//   table binds here; engine/CWoundMorphs.h declares it so). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00757990, 402 bytes (+ int3 padding), `ret 4`.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, vector<pair<EBodyLocation, CEntry>>::resize(n,
//   const T&) 0x007595F0 (manifest label vector<CVectorMap<...>>::resize, propagated), the map's sort 0x007597C0
//   (`__fastcall` first/last, comparator by value; manifest "CSoundPairHeap_MakeHeap").
// Layout: Ego_r.pdb CWoundMorphs { CVectorMap<EBodyLocation, CEntry> Morphs } -- the PDB vector is 16 bytes (Compare
//   +0x10, Dirty +0x11), retail STLport's is 12 (Compare +0xC, Dirty +0xD), as the landed CSkeletalMorphs::
//   TransferBinaryIn 0x0081AED0; pair<EBodyLocation, CEntry> is 0x2C bytes (CEntry: 9 longs + float, as the landed
//   CTCWound::AddWound 0x00757B30).
// Shape: the trailing 4-byte field is read back into `count` (retail reads both into the dead stream-arg slot, frame
//   0x30); CEntry's user ctor zeroes the longs and sets the float to 0.0f (the float is the one `mov [],0` immediate,
//   the rest share the ebx zero); the inline Read tests `size <= m_remaining` (`cmp eax,[ebp+0x14]; jg`).
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CPERSIST_ORIGINAL_CLASS_TYPES_PASS22
#include "stlport/fable_containers.h"
#include "engine/CDataInputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CWoundMorphs.h"

inline CWoundMorphs::CEntry::CEntry()
    : Location(BODY_LOCATION_NULL), ReplacingTextureIndex(0), ReplacingBumpMapIndex(0), WoundTextureIndex(0), WoundBumpMapIndex(0),
      ScarTextureIndex(0), ScarBumpMapIndex(0), FadeToScarDuration(0), TotalDuration(0), PermanentScarStrength(0.0f)
{
}

void CWoundMorphs::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    unsigned long count;
    stream.Read(&count, sizeof(count));
    Morphs.resize(count, std::pair<EBodyLocation, CEntry>());
    std::pair<EBodyLocation, CEntry>* data = Morphs.size() != 0 ? Morphs.begin() : (std::pair<EBodyLocation, CEntry>*)&Morphs;
    long bytes = Morphs.size() * sizeof(std::pair<EBodyLocation, CEntry>);
    if (bytes > 0)
        stream.Read(data, bytes);
    Morphs.Update();
    stream.Read(&count, sizeof(count));
}
