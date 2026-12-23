// CSimVoice::Add(EReactionSpeechType type, std::std::vector<long>& samples) -- register every sample index of the list under the reaction-speech type, then re-sort the voice map if anything was added
// Retail: Fable.exe (TLC, VC7.1) @ 0x00680A40, 162 bytes, `ret 8` (PDB
//   `?Add@CSimVoice@@QAEXW4EReactionSpeechType@@AAV?$vector@JV?$allocator@J@std@@@std@@@Z`).
// Leaf: ?Add@CSimVoice@@QAEXW4EReactionSpeechType@@AAV?$vector@JV?$allocator@J@std@@@std@@@Z
// Callees: STLport vector<pair<EReactionSpeechType,long> >::_M_insert_overflow @ 0x00680E60 (manifest
//   "std::vector_insert_pairs"), SGI sort<pair*, CKeyPairCompareLess> @ 0x006813A0 (`__fastcall` under /Gr: first in ecx,
//   last in edx, the empty comparator by value on the stack; manifest "CNavigationMesh_SortAndHeapify" is propagated).
// Shape: CVectorMap::Add inlined per sample: the pair temporary {type, samples[i]} (its loop-invariant first word stored
//   once before the loop), STLport push_back (in-place copy forwarding both words from their sources, else the reallocating
//   insert with the `__true_type` tag homed in the type argument's slot), then Dirty = true; the indexed walk re-reads
//   size() each pass. After the loop the map's inline Sort() runs only when dirty.
// Fix (retry 10): STLport pair declares its own copy constructor (the "VC++ 6.0 bug workaround" member): with it VC7.1
//   copies the pair's first word straight from the `type` argument slot in the in-place push_back (and homes the tag there);
//   the growth member has a same-TU body.
// Layout = Ego_r.pdb CSimVoice (28 bytes): Voices +0x08 (CVectorMap: 12-byte vector, Compare +0x14, Dirty +0x15).
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // the growth path stays a call, its body visible in this TU as in retail
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "engine/CVectorMap.h"
#include "engine/EReactionSpeechType.h"
class CSimVoice { public:
    long _padding_[2];                                  // +0x00
    CVectorMap<EReactionSpeechType, long, CKeyPairCompareLess<EReactionSpeechType, long> > Voices;   // +0x08
    void Add(EReactionSpeechType type, std::vector<long>& samples);
};

void CSimVoice::Add(EReactionSpeechType type, std::vector<long>& samples)
{
    for (unsigned long i = 0; i < samples.size(); ++i)
        Voices.Insert(type, samples[i]);
    Voices.Update();
}