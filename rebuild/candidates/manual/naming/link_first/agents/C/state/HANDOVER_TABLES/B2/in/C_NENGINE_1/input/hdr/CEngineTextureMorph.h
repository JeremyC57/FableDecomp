#ifndef FABLE_ENGINE_CENGINETEXTUREMORPH_H
#define FABLE_ENGINE_CENGINETEXTUREMORPH_H
// New header (chunk 2018, CEngineSurfaceCompositionManager rows). Ego_r.pdb CEngineTextureMorph: OriginalTextureIndex +0x00,
// MorphID +0x04, Blends +0x08 (vector<CCompositeBlendDesc>; the retail STLport vector is 12 bytes, so sizeof 0x14 -- the node of
// GeneratedMorphs, map<pair<long,long>,CEngineTextureMorph>, is malloc(0x2C) at 0x00B2CBDD = 0x10 + 8 + 0x14; RenderToTexture
// 0x00B2B458 reads Blends at +0x08 / +0x0C with the 16-byte CCompositeBlendDesc stride). The landed ~CEngineSurfaceCompositionManager
// 0x00B2D1B0 models the same record locally.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CCompositeBlendDesc.h"
class CEngineTextureMorph {
public:
#ifdef FABLE_RETAIL_ENGINE_MORPH_GROWTH_PASS33
    CEngineTextureMorph(const CEngineTextureMorph&);
#endif
    long                             OriginalTextureIndex;   // +0x00
#if defined(FABLE_RETAIL_ENGINE_MORPH_EXTERNAL_ELEMENT_PASS33) && !defined(FABLE_RETAIL_ENGINE_MORPH_GROWTH_PASS33)
    CEngineTextureMorph(const CEngineTextureMorph&);
#endif
    long                             MorphID;                // +0x04
    std::vector<CCompositeBlendDesc> Blends;                 // +0x08
#ifdef FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
    // hand4f opt-in (2026-11-19, row 0x006CA8C0 CEngineTextureMorphSet::AddEngineMorph): Ego_d.pdb CEngineTextureMorph (field list 0xB9D4)
    // lists three constructors: the compiler-generated copy, the user (long, long) one -- FableWin.pdb ??0CEngineTextureMorph@@QAE@JJ@Z 0x01E5F690
    // (tc_appearance_base.obj #4, 44 bytes /Od; Ego_d original_texture, morph_id; retail inlines it into AddEngineMorph; the init list is byte-required) --
    // and the user default one, FableWin ??0CEngineTextureMorph@@QAE@XZ 0x02D87870 (engine_surface_composition_manager.obj #2, 44 bytes /Od; body unread: declaration only).
    CEngineTextureMorph();
    CEngineTextureMorph(long original_texture, long morph_id) : OriginalTextureIndex(original_texture), MorphID(morph_id) { }
#endif
};
FABLE_STATIC_ASSERT_AT(17, sizeof(CEngineTextureMorph) == 0x14);
#ifdef FABLE_RETAIL_CENGINETEXTUREMORPH_COPY_SIZE_BODY
// Opt-in (rows 0x00B2EF70 and 0x00B2F5E0; needs FABLE_RETAIL_ENGINE_MORPH_EXTERNAL_ELEMENT_PASS33, which declares the constructor). Fidelity:
// scaffolding, not retail: the implicit memberwise copy constructor spelled out, so that its copy is size code like its home 0x005BB9FA while the
// rows are speed code. Ends with optimize("", on): include it before a row's own pragma.
#ifndef FABLE_RETAIL_ENGINE_MORPH_EXTERNAL_ELEMENT_PASS33
#error FABLE_RETAIL_CENGINETEXTUREMORPH_COPY_SIZE_BODY needs FABLE_RETAIL_ENGINE_MORPH_EXTERNAL_ELEMENT_PASS33
#endif
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
inline CEngineTextureMorph::CEngineTextureMorph(const CEngineTextureMorph& other)
    : OriginalTextureIndex(other.OriginalTextureIndex), MorphID(other.MorphID), Blends(other.Blends)
{
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
// Fidelity: scaffolding, not retail. Isolate each size-compiled helper from the
// speed-mode mesh caller 00707b10. The 005b9de7, 005ba5ad and 005bbc93 owners
// use size mode. Each block ends with optimize("",on), so include before row pragmas.
#if defined(FABLE_RETAIL_ENGINE_MORPH_EXTERNAL_ELEMENT_PASS33) && !defined(FABLE_RETAIL_ENGINE_MORPH_GROWTH_PASS33)
#include "fable_compiler.h"
#ifdef FABLE_RETAIL_ENGINE_MORPH_ALLOCATE_SIZE_PASS33
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
namespace std {
template<> inline CEngineTextureMorph* allocator<CEngineTextureMorph>::allocate(size_t count,const void*)
{
    return count ? static_cast<CEngineTextureMorph*>(malloc(count*sizeof(CEngineTextureMorph))) : 0;
}
}
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
#ifdef FABLE_RETAIL_ENGINE_MORPH_BASE_SIZE_PASS33
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
namespace std {
template<> inline _Vector_base<CEngineTextureMorph, allocator<CEngineTextureMorph> >::
_Vector_base(size_t count, const allocator<CEngineTextureMorph>& a)
    : _M_start(0), _M_finish(0), _M_end_of_storage(a,0)
{
    _M_start = _M_end_of_storage.allocate(count);
    _M_finish = _M_start;
    _M_end_of_storage._M_data = _M_start + count;
}
}
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
#ifdef FABLE_RETAIL_ENGINE_MORPH_COPY_SIZE_PASS33
#ifdef _MSC_VER
#define FABLE_MESH_RANGE_NOINLINE __declspec(noinline)
#else
#define FABLE_MESH_RANGE_NOINLINE
#endif
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
namespace std {
template<> inline FABLE_MESH_RANGE_NOINLINE CEngineTextureMorph* FABLE_FASTCALL __uninitialized_copy(const CEngineTextureMorph* first,const CEngineTextureMorph* last,CEngineTextureMorph* out,const __false_type&)
{
    CEngineTextureMorph* cur = out;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur,*first);
    return cur;
}
}
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#undef FABLE_MESH_RANGE_NOINLINE
#endif
#endif
#ifdef FABLE_RETAIL_CENGINETEXTUREMORPHSET
// NF62 opt-in (2026-11-17, rows 0x00722270 / 0x007222B0, the CTCAppearanceMorphBase::CMeshMorphSet destructors): Ego_r.pdb CEngineTextureMorphSet
// (one member, CArray<CEngineTextureMorph> Morphs +0; retail 12 bytes) -- no header of its own. Its implicit destructor destroys Morphs, whose
// ~vector<CEngineTextureMorph> retail calls out of line at 0x005BC0D3 (FableWin.pdb ??1?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@QAE@XZ,
// `lea ecx,[esi+0Ch] ; call 0x005BC0D3`): declared here as an explicit specialisation, so only this instantiation leaves the TU and the other
// vectors of the includer keep the inline STLport destructor. Needs engine/CArray.h.
#include "engine/CArray.h"
// Only the screen expands the texture collection. The two primitive constructors
// retain the out-of-line vector destructor declaration.
#if !defined(FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29) && !(defined(FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW) && defined(FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN))
template<> std::vector<CEngineTextureMorph,std::allocator<CEngineTextureMorph> >::~vector();
#endif   // 0x005BC0D3
#if defined(FABLE_RETAIL_ENGINE_MORPH_MESH_ENTRY_PASS33) && !defined(FABLE_RETAIL_ENGINE_MORPH_GROWTH_PASS33)
// Fidelity: scaffolding, not retail. 005bbdf1 builds with size optimization.
// Apply only that owner's mode and restore the command-line flags here.
// Keep the normal vector copy expanded through the value constructor.
// The bounded CArray copy below retains the separate 005bbdf1 call.
#ifdef FABLE_RETAIL_ENGINE_MORPH_VECTOR_SIZE_PASS33
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#endif
namespace std {
template<> FABLE_FORCEINLINE vector<CEngineTextureMorph>::vector(const vector<CEngineTextureMorph>& other)
    : _Vector_base<CEngineTextureMorph, allocator<CEngineTextureMorph> >(other.size(), other.get_allocator())
{
    _M_finish = __uninitialized_copy(static_cast<const CEngineTextureMorph*>(other._M_start),
                                     static_cast<const CEngineTextureMorph*>(other._M_finish),
                                     _M_start, __false_type());
}
}
#ifdef FABLE_RETAIL_ENGINE_MORPH_VECTOR_SIZE_PASS33
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
#endif
class CEngineTextureMorphSet {
public:
#if defined(FABLE_RETAIL_ENGINE_MORPH_MESH_ENTRY_PASS33) && !defined(FABLE_RETAIL_ENGINE_MORPH_GROWTH_PASS33)
    // Fidelity: scaffolding, not retail. Use the shared vector base to
    // construct the same CArray from the value pair's existing morphs.
    CEngineTextureMorphSet() { }
    explicit CEngineTextureMorphSet(const std::vector<CEngineTextureMorph>& source) : Morphs(source) { }
#endif
#if defined(FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29) || (defined(FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW) && defined(FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN))
    const CArray<CEngineTextureMorph>& PeekEngineMorphs() const { return Morphs; }
#endif
#ifdef FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29
protected:
#endif
    CArray<CEngineTextureMorph> Morphs;
#ifdef FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29
public:
#endif                       // +0x00
#ifdef FABLE_RETAIL_CENGINETEXTUREMORPHSET_CLEARALL
    void ClearAll();                                   // 0x006CA8B0 (row 0x0071DE80; Ego_r.pdb and FableWin.pdb)
#endif
#ifdef FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDTEXTUREMORPH_PASS26
    void AddTextureMorph(long original_texture,const CCompositeBlendDesc& blend);
#endif
#ifdef FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDENGINEMORPH
    // hand4f opt-in (2026-11-19, row 0x006CA8C0): Ego_r.pdb / FableWin.pdb ?AddEngineMorph@CEngineTextureMorphSet@@IAEPAVCEngineTextureMorph@@J@Z
    // (protected; Ego_d field list 0x270FB; out of line in retail at 0x006CA8C0, called by AddTextureMorph 0x006CA950). Needs
    // FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS for the body.
protected:
    CEngineTextureMorph* AddEngineMorph(long original_texture);
public:
#endif
#ifdef FABLE_RETAIL_CENGINETEXTUREMORPHSET_HPORT_006CA950
    // hport opt-in (add-only, off by default): the retail declaration this header lacks (PDB spelling ?AddTextureMorph@CEngineTextureMorphSet@@QAEXJABVCCompositeBlendDesc@@@Z).
public:
    void AddTextureMorph(long, CCompositeBlendDesc const&);
#endif
};
FABLE_STATIC_ASSERT_AT(30, sizeof(CEngineTextureMorphSet) == 0xC);
#endif
#ifdef FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29
// Retail destruction owners 005bbbce, 005bbf80 and 005bc0d3 are size-compiled.
#if defined(_MSC_VER)
#pragma optimize("s",on)
#endif
namespace std {
template<> inline void _Destroy(CEngineTextureMorph* p) { p->~CEngineTextureMorph(); }
template<> inline void FABLE_FASTCALL __destroy_aux(CEngineTextureMorph* first,CEngineTextureMorph* last,const __false_type&) {for(;first!=last;++first) _Destroy(&*first);}
#ifdef FABLE_RETAIL_ENGINE_MORPH_DESTROY_SIZE_PASS33
// Fidelity: scaffolding, not retail. The 005bc0c6 owner uses /Os. This
// forwarding specialization shares the size scope and reset of ~vector below.
template<> FABLE_FORCEINLINE void FABLE_FASTCALL _Destroy(CEngineTextureMorph* first, CEngineTextureMorph* last)
{
    __destroy(first,last,static_cast<CEngineTextureMorph*>(0));
}
#endif
template<> inline vector<CEngineTextureMorph>::~vector(){_Destroy(this->_M_start,this->_M_finish);}
}
#if defined(_MSC_VER)
#pragma optimize("t",on)
#endif
#endif
#ifdef FABLE_RETAIL_ENGINE_MORPH_GROWTH_PASS33
#include "fable_compiler.h"

// The PC size-compiled element and vector constructors also serve the speed-compiled
// append and reallocation paths. Only the range loops expand the blend allocation.
#if defined(_MSC_VER)
#pragma optimize("s",on)
#define FABLE_MORPH_RANGE_NOINLINE __declspec(noinline)
#else
#define FABLE_MORPH_RANGE_NOINLINE
#endif
namespace std {
template<> inline CEngineTextureMorph* allocator<CEngineTextureMorph>::allocate(size_t count, const void*)
{
    return count ? static_cast<CEngineTextureMorph*>(malloc(count * sizeof(CEngineTextureMorph))) : 0;
}

template<> inline FABLE_MORPH_RANGE_NOINLINE CCompositeBlendDesc* FABLE_FASTCALL
__uninitialized_copy(const CCompositeBlendDesc* first, const CCompositeBlendDesc* last,
                     CCompositeBlendDesc* out, const __false_type&)
{
    CCompositeBlendDesc* cur = out;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}

template<> inline void _Destroy(CEngineTextureMorph* p)
{
    p->CEngineTextureMorph::~CEngineTextureMorph();
}

template<> FABLE_FORCEINLINE CCompositeBlendDesc* allocator<CCompositeBlendDesc>::allocate(size_t n, const void*)
{
    return n ? static_cast<CCompositeBlendDesc*>(malloc(n * sizeof(CCompositeBlendDesc))) : 0;
}

template<> inline _Vector_base<CCompositeBlendDesc, allocator<CCompositeBlendDesc> >::
_Vector_base(size_t n, const allocator<CCompositeBlendDesc>& a)
    : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0)
{
    _M_start = _M_end_of_storage.allocate(n);
    _M_finish = _M_start;
    _M_end_of_storage._M_data = _M_start + n;
}

template<> inline vector<CCompositeBlendDesc>::vector(const vector<CCompositeBlendDesc>& other)
    : _Vector_base<CCompositeBlendDesc, allocator<CCompositeBlendDesc> >(other.size(), other.get_allocator())
{
    _M_finish = __uninitialized_copy(static_cast<const CCompositeBlendDesc*>(other._M_start),
                                     static_cast<const CCompositeBlendDesc*>(other._M_finish),
                                     _M_start, __false_type());
}

template<> inline void _Construct(CEngineTextureMorph* at, const CEngineTextureMorph& item)
{
    new(at) CEngineTextureMorph(item);
}
}

// Keep the out-of-line 35-byte element copy and its call to the 55-byte blend vector copy.
#if defined(_MSC_VER)
#pragma inline_depth(2)
#endif
inline CEngineTextureMorph::CEngineTextureMorph(const CEngineTextureMorph& source)
    : OriginalTextureIndex(source.OriginalTextureIndex), MorphID(source.MorphID), Blends(source.Blends)
{
}
#if defined(_MSC_VER)
#pragma inline_depth()
#pragma optimize("",on)
#endif

namespace std {
template<> inline FABLE_MORPH_RANGE_NOINLINE CEngineTextureMorph* FABLE_FASTCALL
__uninitialized_copy(CEngineTextureMorph* first, CEngineTextureMorph* last,
                     CEngineTextureMorph* out, const __false_type&)
{
    CEngineTextureMorph* cur = out;
    for (; first != last; ++first, ++cur)
        new(cur) CEngineTextureMorph(*first);
    return cur;
}

template<> inline FABLE_MORPH_RANGE_NOINLINE CEngineTextureMorph* FABLE_FASTCALL
__uninitialized_fill_n(CEngineTextureMorph* first, unsigned n,
                       const CEngineTextureMorph& value, const __false_type&)
{
    CEngineTextureMorph* cur = first;
    for (; n > 0; --n, ++cur)
        new(cur) CEngineTextureMorph(value);
    return cur;
}
}
#undef FABLE_MORPH_RANGE_NOINLINE
#endif
#if defined(FABLE_RETAIL_ENGINE_MORPH_MESH_ENTRY_PASS33) && !defined(FABLE_RETAIL_ENGINE_MORPH_GROWTH_PASS33)
// Preserve the out-of-line vector copy when copying an existing entry.
// The size owner is 005bbdf1. Bound only this forwarding CArray member.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> inline CArray<CEngineTextureMorph>::CArray(const CArray<CEngineTextureMorph>& source)
    : std::vector<CEngineTextureMorph>(source) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#endif
#endif // FABLE_ENGINE_CENGINETEXTUREMORPH_H
