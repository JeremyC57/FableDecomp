// CSkeletalMorphResourceManager::CSkeletalMorphResourceManager() -- construct the skeletal-morph resource manager singleton: CTBaseSingleton base, then an empty CachedMorphs map (STLport header node allocated and self-linked)
// Leaf: ??0CSkeletalMorphResourceManager@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members RefCount->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AE2A0, 65 bytes (80 with padding), plain `ret` (__fastcall, returns this).
// Identity: the stored vtable 0x01238F84 is `.?AVCSkeletalMorphResourceManager@@` by its RTTI locator (slot 0 is the
//   scalar deleting destructor 0x004AE3B0, landed); Ego_r.pdb `??0CSkeletalMorphResourceManager@@QAE@XZ`; callers
//   0x004A2EF1, 0x004A76DD, 0x004AE379 (the CTBaseSingleton Get / Reset paths).
// Callees: 0x00BFEA0E malloc (STLport malloc allocator: `_M_header.allocate(1)` folds to malloc(0x1C)).
// Layout: Ego_r.pdb CSkeletalMorphResourceManager (vptr +0; map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> >
//   CachedMorphs +4: retail STLport map = header +4, node count +8, empty comparator +0xC); nodes are 0x1C bytes
//   (_Rb_tree_node_base 0x10 + CCharString 4 + the 8-byte CCountedPointer).
// Shape: the inline protected CTBaseSingleton() base ctor (its vtable store dead), STLport `_Rb_tree()`:
//   `_Rb_tree_base(a) : _M_header(a, 0) { _M_header._M_data = _M_header.allocate(1); }`, then `_M_node_count(0)` and
//   `_M_empty_initialize()` (color red = 0, root 0, leftmost = rightmost = header).
// Label correction: catalogued as `LTextTree_InitSentinel`; the real routine is the CSkeletalMorphResourceManager ctor.
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32   // ??_G of the base 0x004A7D00
// Inline-budget: FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32 (shared header) -- the base destructor is expanded in both ??_G.
#define FABLE_RETAIL_CSKELETALMORPHRESOURCEMANAGER_INLINE_CTOR
#define FABLE_RETAIL_CSKELETALMORPHRESOURCEMANAGER_IMPLICIT_DTOR   // ??_G 0x004AE3B0
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY   // Reset 0x004A9A80
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSkeletalMorphResourceManager.h"

// Implicit in the original: world.obj of FableWin.pdb holds it without line records. So the shared header's inline form is used, a pick-any copy.
// Its caller in Fable.exe is CTBaseSingleton<CSkeletalMorphResourceManager>::Get 0x004AE360 (66 bytes, in FableWin.pdb and Ego_d.pdb). VC7.1 writes the constructor out for it.
template CSkeletalMorphResourceManager& FABLE_FASTCALL CTBaseSingleton<CSkeletalMorphResourceManager>::Get();
