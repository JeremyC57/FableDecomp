// C3DSkeletalMorph::Reset() -- drop every morph parameter (erase(begin(), end())) and release the combined morph
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A45410, length 93 bytes (padded to 96).
// Leaf: ?Reset@C3DSkeletalMorph@@QAEXXZ
// Label correction: the catalog "_Dest_val<..., std::pair<unsigned long, CCountedPointer<CFaction>>>" is propagated.
// Both callers (CTCSkeletalMorph::ForceSkeletalMorph 0x007864CD and CalculateSkeletalMorph 0x0078670E) call it on
// `[this+1Ch]` = CTCSkeletalMorph::PSkeletalMorph.Data (Ego_r.pdb, retail +0x1c with the 12-byte CArray), a
// C3DSkeletalMorph; Ego_r.pdb lists ?Reset@C3DSkeletalMorph@@QAEXXZ, and the body empties MorphParameters (+4) and
// releases CombinedMorph (+0x10) -- the layout of the landed C3DSkeletalMorph destructor 0x00A44EB0.
// Callees: _Move<CCountedPointer*>(first, last, dest, tag, bool) @ 0x00A46460 (landed), _Destroy_range(first, last, tag&)
//          @ 0x00A464E0 (landed), the count block's destroy (+4, data in ecx), operator delete @ 0x00BFE9BC.
// Shape: the VC6-era `erase(begin(), end())` without an empty-range test (GOTCHAS 24n): last read before first, both
// tags homed in the high byte of the `push ecx` slot, the moved-to end kept in edi; the counted-pointer reset nulls
// the block word BEFORE the data word (the destructor order Data, Info gives the stores swapped). One zero register.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
#define FABLE_RETAIL_C3DSKELETALMORPH_PARAMETER_CALLS
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DSkeletalMorph.h"
// The unused copy has the statement order of its home (Data before Info).
template<> inline void CCountedPointer<C3DSkeletalMorphParameter>::ReleaseData()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}

void C3DSkeletalMorph::Reset()
{
    MorphParameters.clear();
    CombinedMorph.ReleaseData();
}
