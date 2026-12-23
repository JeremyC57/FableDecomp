// CVectorMap_AnimEvents::Add(const unsigned long&, const CSmallVector<NAnimationEvents::CEvent,32>&) -- CVectorMap<unsigned long, CSmallVector<CEvent,32>>: appends a {key, events} pair to the vector at +0 and marks the map dirty (+0xd, re-sorted on the next lookup)
// Leaf: ?Insert@?$CVectorMap@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@@QAEXABKABV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FCF40, length 76 bytes (+4 int3 padding).
// Callees: CSmallVector<NAnimationEvents::CEvent,32>::Copy(const CSmallVector&) @ 0x006FB5C0 (frees the old block with
// operator delete[], allocates size*8 bytes, copies the 8-byte events), the pair vector's push_back @ 0x006FCD90,
// operator delete[] @ 0x00BFEB1C (the pair temporary's CSmallVector destructor).
// Label correction: the manifest "CTCSkeletalMorph::AddSkeletalMorph" is propagated over seven CVectorMap<K,V>::Add
// instantiations (this chunk: 0x006A3DA0, 0x006FCF40, 0x0077F270, 0x00A41A70, 0x00A72B90, 0x00AF2910, 0x00AF3A40).
// PDB CVectorMap<K,V,CKeyPairCompareLess<K,V>> = vector (retail 12 bytes) + Compare (+0xc, empty) + Dirty (+0xd).
// Shape: the pair temporary is built by an inline pair constructor (key word first, then the CSmallVector copy
// constructor = two zero words + Copy(other)); it lives in an inner scope so its destructor (`delete[] m_pData`, the
// out-of-line operator delete[] with `add esp,4`) runs before the Dirty store.
// Model (2026-12-23): the local container stand-ins replaced by stlport/fable_containers.h, engine/CSmallVector.h and engine/NAnimationEvents_CEvent.h.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
#include "engine/CVectorMap.h"
typedef CSmallVector<NAnimationEvents::CEvent, 32> Events;
template void CVectorMap<unsigned long, Events>::Insert(const unsigned long&, const Events&);
