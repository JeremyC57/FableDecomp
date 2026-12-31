// std::vector::insert(iterator position, const value_type& x) -- (vector<pair<unsigned long, CCountedPointer<CVertexBufferWin32> > >) STLport single-element insert: construct at the end when position is end(), else copy the last element up one, shift [position, finish - 2) back by one and assign a copy of x at position; with no spare capacity grow through _M_insert_overflow; returns begin() + the original index
// Leaf: ?insert@?$vector@U?$pair@KV?$CCountedPointer@VCVertexBufferWin32@@@@@std@@V?$allocator@U?$pair@KV?$CCountedPointer@VCVertexBufferWin32@@@@@std@@@2@@std@@QAEPAU?$pair@KV?$CCountedPointer@VCVertexBufferWin32@@@@@2@PAU32@ABU32@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B8F950, 293 bytes (+ int3 padding), thiscall, `ret 8`.
// Identity (proven): the landed _M_insert_overflow 0x00B8F840 and __copy_backward 0x00B8EF60 are this vector's
//   (vector<pair<unsigned long, CCountedPointer<CVertexBufferWin32> > >, CEngineOcclusionManager::FlareVertexBuffers;
//   both rows name this function as their caller); the only caller is CEngineOcclusionManager::SelectFlareTestVertexBuffer
//   0x00B8DCD0 (call 0x00B8DEED). STLport 4.6 vector.h `insert(iterator, const _Tp&)` verbatim. The manifest label
//   "Vector_InsertWithMove_Element" is descriptive.
// Callees: __copy_backward 0x00B8EF60 (via the inline __copy_backward_ptrs: tag homed in the dead x slot, null distance),
//   pair::operator= 0x00B8EC90 (the implicit copy assignment, here out of line; its only caller is this function),
//   _M_insert_overflow 0x00B8F840 (tag homed in the live x slot), operator delete 0x00BFE9BC and the count block's
//   DeleteFunc (`call [Info+4]`, Data in ecx) from x_copy's inline ~CCountedPointer.
// Shape: the tag-taking callees have their bodies in view (fable_containers.h), which never read their tags (the live-slot tag rule); x_copy is the
//   12-byte frame; both placement constructions keep VC7.1's null test.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the release copy equals the landed row (CVertexBufferWin32 0x00B8E770)
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CVertexBufferWin32;

typedef std::pair<unsigned long, CCountedPointer<CVertexBufferWin32> > CVertexBufferEntry;
template std::vector<CVertexBufferEntry>::iterator std::vector<CVertexBufferEntry>::insert(iterator, const CVertexBufferEntry&);
