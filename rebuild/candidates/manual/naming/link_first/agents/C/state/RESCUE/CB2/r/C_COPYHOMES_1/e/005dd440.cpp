// CAnimationSet::TransferBinaryIn(CMemoryDataInputStream* stream) -- read the animation count, resize the animation map to it, read each (key, CAnimationEntry) pair, then the default flags / transition time / delay and the default group name
// Leaf: TransferBinaryIn
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DD440, length 545 bytes (ret 4).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the slow path of the inlined 4-byte reads, as the
//          landed CPersistTraits<long>::TransferBinaryIn 0x0040FE60), vector<pair<unsigned long, CAnimationEntry> >::resize
//          @ 0x005E39E0 (manifest "vector<CTCInventoryMap::CUIMiniMapMarker>::resize" is a propagated byte twin; 20-byte
//          elements), CAnimationEntry::TransferBinaryIn @ 0x005DD090, CDefString::TransferBinaryIn @ 0x0044FC00.
// Layout: Ego_r.pdb CAnimationSet (36 bytes PDB, 32 retail: the CVectorMap's STLport vector is 12 bytes, so DefaultFlags
//         +0x10, DefaultTransitionTime +0x14, DefaultDelay +0x18, DefaultGroup +0x1c); CAnimationEntry {BankIndex, AnimName,
//         GroupName, Components} 16 bytes (CDefString default -1, CIVCountedPointer default 0, BankIndex uninitialised).
// Naming (NF491 sr491): self ?TransferBinaryIn@CAnimationSet@@QAEXPAVCMemoryDataInputStream@@@Z -> ?TransferBinaryIn@CAnimationSet@@QAEXAAVCMemoryDataInputStream@@@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY     // ~CAnimationEntry as its home 0x00450BBA
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CANIMATIONENTRY_TRANSFER_IN
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "rebuild_abi.h"   // at global scope: the DECL opt-in includes it inside namespace std
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"
void CAnimationSet::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    unsigned long count = stream.ReadULONG();
    Anims.resize(count);
    for (unsigned long i = 0; i < count; ++i) {
        Anims[i].first = stream.ReadULONG();
        Anims[i].second.TransferBinaryIn(stream);
    }
    DefaultFlags = stream.ReadSLONG();
    DefaultTransitionTime = stream.ReadSLONG();
    DefaultDelay = stream.ReadSLONG();
    DefaultGroup.TransferBinaryIn(stream);
}
