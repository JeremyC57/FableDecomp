// std::vector::_M_insert_overflow(CMeshMorphSetParts* position, const CMeshMorphSetParts& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport non-POD growth of a mesh morph set's part list (vector<CTCAppearanceMorphBase::CMeshMorphSet::CMeshMorphSetParts>): allocate old + max(old, n), copy the head, place the n copies, copy the tail, destroy and free the old block
// Flags: /Gr
// Leaf: ?_M_insert_overflow@?$vector@VCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@V?$allocator@VCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@@std@@@std@@IAEXPAVCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@ABV345@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00728D10, length 216 bytes (+ int3 padding), thiscall, `ret 14h`.
// Callers: the same vector's _M_fill_insert 0x00728DF0 (0x00728EFE, the no-room arm; reached from resize 0x00728F20).
// Callees: malloc @ 0x00BFEA0E (inline allocate: `n != 0 ? malloc(n * 16) : 0`), __uninitialized_copy @ 0x00728B10
//   (landed, twice), __uninitialized_fill_n @ 0x00728A40 (landed), STLport vector<CEngineTextureMorph>::vector(const vector&)
//   @ 0x005BBDF1 (landed; the fill_len == 1 arm's inline element copy: CMeshMorphSetParts' implicit copy expands the implicit
//   CEngineTextureMorphSet and CArray<CEngineTextureMorph> copies down to it), __destroy_aux @ 0x00722130 (landed; _M_clear's
//   _Destroy of the old range), free @ 0x00BFEA14. The three helpers are __fastcall (first/n in ecx, last in edx).
// Label: catalog "std::vector_InsertAndGrow_Pair" is descriptive.
// Element (16 bytes, `sar eax,4`): {unsigned long key; CArray of 20-byte records} with the record {long, long, vector of
//   16-byte PODs} (the landed destroy 0x00722130 and copy 0x005BBDF1). That is Ego_r.pdb's CTCAppearanceMorphBase::
//   CMeshMorphSet::CMeshMorphSetParts {ulong MeshIndex; CEngineTextureMorphSet TextureMorphs;} with CEngineTextureMorphSet
//   {CArray<CEngineTextureMorph> Morphs;} and CEngineTextureMorph {long OriginalTextureIndex; long MorphID;
//   vector<CCompositeBlendDesc> Blends;} at the retail 12-byte vector (the PDB's 20 / 16 / 24 bytes); the bodies sit in
//   the CTCRandomAppearanceMorph (a CTCAppearanceMorphBase) neighbourhood.
// Shape: STLport 4.6 verbatim, as 0x00721060 of this chunk (max by const reference into the `push ecx` local, the tag
//   temporaries homed in the atend slot through the visible STLport bodies of the out-of-line helpers, _M_clear / _M_set
//   inline), here with a non-trivial _Destroy: the out-of-line __destroy_aux(first, last, __false_type) before the free.
// Binder (NF392, T3 nf383 0x009B7870 / ruling R5): CArray<T> derives from the STLport vector with no special members of its own, as
//   in the landed same-TU sibling 0x00728DF0 (_M_fill_insert), so the element copy binds STLport's
//   ??0?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@QAE@ABV01@@Z (0x005BBDF1, FableWin.pdb), not
//   the CArray copy the old model declared out of line. VC7.1 also emits the implicit CArray<CEngineTextureMorph> copy / destructor
//   as pick-any COMDATs (19-byte forwarder / 5-byte `jmp` thunk), like 0x00728DF0 and like the retail TUs that kept them.
// Flags (NF397, T3 nf395 0x00728D10): the TU is /Gr (NF395 / landing nf395_b1: retail's unreferenced out-of-line
//   _Construct<CMeshMorphSetParts> at 0x00728A20 takes p in ecx and the value in edx, and STLport writes no calling-convention keyword),
//   so the row compiles /Gr, as the landed same-unit rows
//   0x00728A40 / 0x00728B10 / 0x00728B50 (build entry: CompilerFlags '/O2 /Oy /W3 /Gr'). Placement new is <new>'s (explicit __cdecl).
#define FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29           // ~vector<CEngineTextureMorph> 0x005BC0D3 with its body, compiled for size as in Fable.exe: 0x00722130 expands it, the implicit ~CArray jumps to it
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE   // that ~vector calls __destroy_aux 0x005BBF80 itself (30 bytes instead of 35 without this switch)
#define FABLE_RETAIL_ENGINE_MORPH_DESTROY_SIZE_PASS33    // the range _Destroy 0x005BC0C6 is size code too (44 bytes instead of 13 without this switch)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CEngineTextureMorph.h"
#ifdef _MSC_VER
#pragma optimize("s", on)      // the compiler writes ~CEngineTextureMorphSet and ~CArray<CEngineTextureMorph> here: size code in Fable.exe (0x005BC0F6, 5 bytes: a jump to 0x005BC0D3)
#endif
#include "engine/CTCAppearanceMorphBase.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

typedef CTCAppearanceMorphBase::CMeshMorphSet::CMeshMorphSetParts TMeshMorphSetParts;

namespace std {
template<> vector<CEngineTextureMorph>::vector(const vector<CEngineTextureMorph>& x);   // 0x005BBDF1
}

template void std::vector<TMeshMorphSetParts>::_M_insert_overflow(TMeshMorphSetParts*, const TMeshMorphSetParts&,
    const std::__false_type&, unsigned int, bool);
