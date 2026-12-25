// CPhysicsFacesSegmentLeaf::~CPhysicsFacesSegmentLeaf() -- free the triangle index array, fall back to the base vtable
// Leaf: ??1CPhysicsFacesSegmentLeaf@@MAE@XZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A87140, length 33 bytes.
// Callee: free @ 0x00BFEA14 (the CArray<unsigned short> buffer).
// Identity: the manifest label "CSystemRegistry::~CSystemRegistry" is propagated over a byte-identical
// shape; the body stores vtable 0x0129DEA4 (CPhysicsFacesSegmentLeaf, rtti-vtables.tsv) and 0x0129DE70
// (CIPhysicsFacesSegmentBase), and its only caller is the leaf's deleting destructor 0x00A87120 (slot 3).
//
// Shape: own vtable store, the member CArray's inline destructor (`if (first) free(first)`, the PDB
// member TriangleListIndex at +0x04 -- the landed GetNoFaces 0x00A860F0 reads its first/last at +4/+8),
// then the base's empty inline destructor, which only re-stores the base vtable. The retail CArray is
// three pointers (0x0c bytes). Both classes come from their engine headers.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#include "engine/CArray.h"
#include "engine/CIPhysicsFacesSegmentBase.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"

// noinline: the deleting destructor 0x00A87120 calls this function in Fable.exe; without it this object holds a copy with the body expanded.
__declspec(noinline) CPhysicsFacesSegmentLeaf::~CPhysicsFacesSegmentLeaf()
{
}
