// Retail opt-in (Codex 2026-11-10): complete original types from both PDBs and native field/virtual offsets; see 00b396e0 NAMING_EVIDENCE.md.
#ifndef FABLE_ENGINE_CENGINEPRIMITIVEHANDLE_H
#define FABLE_ENGINE_CENGINEPRIMITIVEHANDLE_H
#include "fable_compiler.h"
// Retail declaration (Codex pass 11): Ego_r TPI0xb241, public CBaseClass
// +0 and private CIVCountedPointer<CEnginePersistentPrimitiveBase> Data +4,
// sizeof8; native global objects at013baf44/013baf4c and vtable0122f598.
#include "engine/CBaseClass.h"
#include "engine/CEnginePersistentPrimitiveBase.h"
#include "engine/CIVCountedPointer.h"
#if defined(FABLE_RETAIL_STLP_VECTOR_CENGINEPRIMITIVEHANDLE_SPEED_BODIES)
// Part 1 of the per-type opt-in at the end of this file (wfm4 STAM, row 0x00652FA4). Fidelity: scaffolding, not retail. The resize
// owner 0x00443F90 destroys its default handle temporary with the plain CIVCountedPointer::Release() body (the one used when
// FABLE_RETAIL_CIVCOUNTEDPOINTER is not defined): release, Delete at zero, then `Object = 0` on every path (0x00444028 `mov [esp+0Ch],0`
// also reached from the null test at 0x00443FFA). A TU that defines FABLE_RETAIL_CIVCOUNTEDPOINTER (with _RELEASE_FORCEINLINE for its
// Clear -> Reset -> Release chains) stores the zero inside the null test only, so its resize copy differs by that store. This explicit
// specialization of the Data member's destructor spells that plain Release() body in place (the default `~CIVCountedPointer() { Release(); }`
// with that body, same semantics); it is declared before CEnginePrimitiveHandle so the handle's destructor uses it. Only for the default
// destructor branch of engine/CIVCountedPointer.h.
#if defined(FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30) || defined(FABLE_RETAIL_CTHINGMARKER_DRAW_PASS29) || defined(FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR) || defined(FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT)
#error FABLE_RETAIL_STLP_VECTOR_CENGINEPRIMITIVEHANDLE_SPEED_BODIES specializes the default ~CIVCountedPointer only
#endif
template<> inline CIVCountedPointer<CEnginePersistentPrimitiveBase>::~CIVCountedPointer() {
    CIVCountedPointeeBase* object = Object;
    if (object && object->Release() == 0) object->Delete();
    Object = 0;
}
#endif
#if defined(FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30) && defined(_MSC_VER)
#pragma optimize("ty", on)
#endif
class CEnginePrimitiveHandle : public CBaseClass {
public:
#ifdef FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
    // Inline-budget: this Draw expands the original handle constructor at the native submission sites.
    FABLE_FORCEINLINE
#endif
    CEnginePrimitiveHandle() { }
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_COPY_DECL
    // NF61 opt-in (round 7, row 0x005BBBA5 map<long, CEnginePrimitiveHandle>::_M_create_node): the copy constructor, out of line in
    // retail (0x0043F450: store this class's vtable 0x0122F598, copy Data and add a reference: `test edx,edx ; je ; inc [edx+4]`),
    // called from the pair<long const, CEnginePrimitiveHandle> copy constructor COMDAT 0x005BB37D. Declaration only.
    CEnginePrimitiveHandle(const CEnginePrimitiveHandle& other);
#endif
#if defined(FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY)
    // Opt-in (rows 0x005BBBA5 and 0x005BBCBE): the destructor, declared only. These units call it at most from
    // a deleting destructor; the default body below would leave a copy (47 or 60 bytes) that differs from the home 0x0041C4A0 (93 bytes).
    virtual ~CEnginePrimitiveHandle();                                   // 0x0041C4A0
#elif defined(FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DTOR)
    // Original FableWin01909120: Clear then implicit member and base destructors.
    virtual ~CEnginePrimitiveHandle() { Clear(); }
#elif defined(FABLE_RETAIL_CENGINEPRIMITIVEHANDLE) && defined(FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR)
    // Nested opt-in (chunk 763, row 0x00441EE0): retail's inline destructor is Clear() then the member's own release
    // (0x0041C500 ??_G: notify at count 1, Reset(0), then ~CIVCountedPointer releases again).
    FABLE_FORCEINLINE virtual ~CEnginePrimitiveHandle() { Clear(); }
#else
    virtual ~CEnginePrimitiveHandle() {
        if (!Data.IsNull() && Data->GetRefCount() == 1) Data->NotifyReleased(*this);
    }
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_WASRENDERED
    // Opt-in (row 0x004BC620): FableWin.pdb and Ego_d.pdb, public, expanded in Fable.exe (0x004BC63C). No layout change.
    bool WasRendered() const { return !Data.IsNull() && Data->WasRendered(); }
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_SETDATA_FORCEINLINE
    // Nested opt-in (rows 0x00B3A180 CEnginePrimitiveAttachmentManager::SetAttachedPrimitive and 0x00BBCF70 CEngineInternalPrimitiveParticleGroup::
    // SetChildPrimitive): the same text, forced. Retail expands it in place in both (0x00B3A1E4..0x00B3A221, 0x00BBD0DE..0x00BBD11D); the plain inline is
    // called out of line there.
    FABLE_FORCEINLINE
#endif
    void SetData(CEnginePersistentPrimitiveBase* data){Clear();Data.Reset(data);}
    bool IsNull()const{return Data.IsNull();}
    long GetType()const{return Data->GetType();}
    CEnginePersistentPrimitiveBase& GetData()const{return *Data.operator->();}
#elif defined(FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DATA)
    bool IsNull()const{return Data.IsNull();}
    CEnginePersistentPrimitiveBase& GetData()const{return *Data;}
    const CEnginePersistentPrimitiveBase& PeekData()const{return *Data;}
    void SetData(CEnginePersistentPrimitiveBase* data){Clear();Data.Reset(data);}
#else
    void SetData(CEnginePersistentPrimitiveBase* data);
#endif
#ifdef FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
    // Chunk 740 (0x00B03CA0): FableWin.pdb ??4CEnginePrimitiveHandle@@QAEABV0@ABV0@@Z (inline in retail): the counted Data assignment.
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE
    // NF56 opt-in (row 0x00AFE9B0 CParticle::SetPrimitiveInfo): retail expands the handle assignment in place there (Clear, then the
    // counted Data assignment); the same text, FABLE_FORCEINLINE. Default unchanged.
    FABLE_FORCEINLINE
#endif
    const CEnginePrimitiveHandle& operator=(const CEnginePrimitiveHandle& other) {
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
        Clear();
#endif
        Data=other.Data;return *this;
    }
#endif
#if defined(FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DECL_ONLY) || defined(FABLE_RETAIL_ICONTEXT_CLEAR_OUTOFLINE_PASS29)
    // Retail opt-in (NF432, row 0x00644627 NPlayerGui::CDrawBase::ClearPrimitivesIfNecessary): FableWin.pdb ?Clear@CEnginePrimitiveHandle@@QAEXXZ,
    // declaration only. That TU only takes Clear's address for mem_fun_ref (`push 41BE70h`) and calls retail's out-of-line copy
    // 0x0041BE70 through for_each; an inline body here would add a pick-any Clear copy that differs from 0x0041BE70 (44 v 57 bytes).
    // Codex pass 29 (FABLE_RETAIL_ICONTEXT_CLEAR_OUTOFLINE_PASS29, CIconText rows): the same declaration-only Clear.
    void Clear();                                                        // 0x0041BE70
#elif defined(FABLE_RETAIL_CENGINEPRIMITIVEHANDLE) && defined(FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE)
    // Nested opt-in (bwf2, row 0x007CACB0 CTCHeroReceiveItems::GlobalUpdate): the same Clear text as below, FABLE_FORCEINLINE. Retail
    // expands both Clear sites of that 2974-byte function (0x007CAD10, 0x007CAEE4) while VC7.1's inline scorer (c2 trace: c1 52..54,
    // score 74..108 against the threshold 74 at static frequency 1/4 and 1/8) keeps the plain inline out of line.
    FABLE_FORCEINLINE void Clear() {
        if (Data.GetRefCount() == 1) Data->NotifyReleased(*this);
        Data.Reset(0);
    }
#elif defined(FABLE_RETAIL_CENGINEPRIMITIVEHANDLE)
    // Retail opt-in (chunk 737, CPSCLight::PreparePrimitives 0x00B19C60; the landed CPSCLight::Kill 0x00B19C20 model): FableWin.pdb
    // ?Clear@CEnginePrimitiveHandle@@QAEXXZ, inline in retail: the last handle notifies the primitive (slot 3), then `Data = 0`
    // through the counted pointer's Reset (needs FABLE_RETAIL_CIVCOUNTEDPOINTER: release inside the null test, then the second store).
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_FORCEINLINE_CLEAR
    // Nested opt-in (chunk 2056, row 0x0048E78E CSubtitleRenderer::DrawButtonGraphics): the same body, forced. The subtitle TU is
    // size-optimised; retail expands Clear() on primitive_handles[1] in place (0x0048EE4B..0x0048EE84: GetRefCount, the slot-3
    // NotifyReleased call, the release inside the null test and the two stores), where c2 calls a plain-inline copy out of line in
    // a size TU (it refuses plain inlines over its size limit without a score, so no /d2inlT reaches it). One text for all rows.
    FABLE_FORCEINLINE
#endif
    void Clear() {
        if (Data.GetRefCount() == 1) Data->NotifyReleased(*this);
        Data.Reset(0);
    }
#else
    void Clear() {
        if (!Data.IsNull() && Data->GetRefCount() == 1) Data->NotifyReleased(*this);
        Data.Release();
    }
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER_UPDATE
    unsigned long GetReferenceCount()const{return Data.GetRefCount();}
#endif
private:
    CIVCountedPointer<CEnginePersistentPrimitiveBase> Data;
};
#if defined(FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30) && defined(_MSC_VER)
#pragma optimize("", on)
#endif
FABLE_STATIC_ASSERT_AT(76, sizeof(CEnginePrimitiveHandle) == 8);
#if defined(FABLE_RETAIL_STLP_VECTOR_CENGINEPRIMITIVEHANDLE_SPEED_BODIES) && defined(_MSC_VER)
// Per-type opt-in (wfm4 STAM, R-WM4SPELL-2; row 0x00652FA4 NPlayerGui::CDrawQuickAccessIcons::Draw). Fidelity: scaffolding, not retail.
// Retail keeps the /O2 bodies of vector<CEnginePrimitiveHandle>::erase(iterator, iterator) (77 bytes at 0x00440D70: the __fastcall
// __copy 0x00440260, then the vacated elements' virtual destructors in an inline loop) and resize(size_type) (177 bytes at 0x00443F90:
// resize(n, _Tp()) expanded around the default handle temporary, erase 0x00440D70 / _M_fill_insert 0x00442350 called, the temporary's
// destructor expanded); both landed rows are /O2 with no pragma. A size TU's end-of-TU instances are 52 / 40 bytes (_Destroy and
// resize(n, x) called out of line). An explicit specialization is an ordinary definition and takes the optimize mode at its own point,
// so both are compiled under optimize("ty", on); `optimize("", on)` then returns to the command line, so the includer gives its size
// mode as /O1, not as a row-head pragma (nf189). The bodies are fable_containers.h's default vector::erase(iterator, iterator) and
// resize(size_type), token for token, with _Tp = CEnginePrimitiveHandle. They sit here, not in fable_containers.h, because the
// specialization needs CEnginePrimitiveHandle complete (resize builds a _Tp()); define the macro before the first include of this
// header, and use neither member before it.
#if defined(FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE) || defined(FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_NOINLINE) || defined(FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL) || defined(FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_OUTOFLINE) || defined(FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31) || defined(FABLE_RETAIL_PALETTE_BUILD_PASS30)
#error FABLE_RETAIL_STLP_VECTOR_CENGINEPRIMITIVEHANDLE_SPEED_BODIES specializes the default inline erase(iterator, iterator) and resize(size_type) only
#endif
#include "stlport/fable_containers.h"
#pragma optimize("ty", on)
namespace std {
template<> inline vector<CEnginePrimitiveHandle,allocator<CEnginePrimitiveHandle> >::iterator
vector<CEnginePrimitiveHandle,allocator<CEnginePrimitiveHandle> >::erase(iterator first,iterator last) {
    iterator result=__copy_ptrs(last,this->_M_finish,first,_IsPODType());
    _Destroy(result,this->_M_finish);this->_M_finish=result;return first;
}
template<> inline void vector<CEnginePrimitiveHandle,allocator<CEnginePrimitiveHandle> >::resize(size_type n) { resize(n,CEnginePrimitiveHandle()); }
}
#pragma optimize("", on)
#endif
#endif
