// C3DAnimFile::AddStringKeyedChunk(const CCharString&, const SNamedChunk&) -- append a {key string, name, chunk} record and mark the file changed
// Leaf: ?Insert@?$CVectorMap@VCCharString@@VC3DMeshVolume@@V?$CKeyPairCompareLess@VCCharString@@VC3DMeshVolume@@@@@@QAEXABVCCharString@@ABVC3DMeshVolume@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pItem->DeleteFunc are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A73840, 151 bytes. Callees: CCharString copy constructor
// 0x0099EC30, the record vector's insert-at-end 0x00A73530 (16-byte records: CCharString key +0, SNamedChunk {Name +4, Chunk +8}; `this` = the vector at +0),
// operator delete 0x00BFE9BC, CCharString destructor 0x0099EAE0.
// The catalog name "C3DAnimFile::C3DAnimFile" is propagated: no constructor (ends by setting the byte at
// +0xD). Twin of 0x00A737B0 with a CCharString key: the 16-byte pair temporary copies the key string,
// then the {CCharString, CCountedPointer} value through its implicit copy, is pushed by address and
// destroyed (inline counted release, value string, key string).
// B_SH_VECOVF_POD (2026-12-22): the vector is the shared STLport one, so the growth call binds the home by its name. Bytes unchanged.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DMeshVolume.h"
#include "engine/CVectorMap.h"

template void CVectorMap<CCharString, C3DMeshVolume, CKeyPairCompareLess<CCharString, C3DMeshVolume> >::Insert(const CCharString& key, const C3DMeshVolume& value);
