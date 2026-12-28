#ifndef FABLE_ENGINE_CDEFPOINTER_H
#define FABLE_ENGINE_CDEFPOINTER_H
// Retail model (hand-written 2026-10-30, class-model migration wave 2): the counted def handle CDefPointer<T>.
// Layout: Ego_r.pdb CDefPointer<T> is 4 bytes, `CDefPointeeBase* Object` at +0 (ghidra_out/struct_layouts_egor.tsv; every
// instantiation). Ego_r inlines every member; the member set is FableWin.pdb's (debug, nothing inlined):
//   ??0..QAE@W4ENullDef@@@Z (332 instantiations), copy ??0..QAE@ABV0@@Z (52), the template converting ctor ??$?0 (e.g.
//   CDefPointer<const CDefClassBase>::CDefPointer<CDefClassBase>(const CDefPointer<CDefClassBase>&)), ??1 (249), ??4 (31),
//   the template ??$?4 operator=<U>, ?Release@..QAEXXZ (249), ?InternalGetObject@..QBEPAVCDefPointeeBase@@XZ (245),
//   ??$SetDynamicCast@$$CBVCDefClassBase@@@..QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z (246), ??C operator-> (229), ??D
//   operator* (42), ?Get@..QBEPBV..XZ (73), ?IsNull@..QBE_NXZ (42), ?Reset@..QAEXPBV..@Z (18), ?GetRefCount@..QBEKXZ (1).
// Inline bodies (retail bytes): retail expands all of them. One template gives both release shapes the landed GetSubDef<T>
// rows show (0x008C79B0 and family): the manager's CDefPointer<CDefClassBase> temporary releases as `mov edi,[eax+4]; ...
// dec edi; ... mov [eax],edi; jne`, the CDefPointer<const T> assignment and destructor as `dec dword ptr [ecx+4]; jne`;
// Release() must hold the pointee in a local (the temporary's Delete call reuses ecx; reloading Object differs).
// Release() decrements the pointee's count in place (Codex pass 11 consolidation 2): 0x00667450
// CThingCreatureBase::ReactToGenericStrike releases its CDefPointer<const CSpecialEffectsDef> locals as `dec dword ptr
// [ecx+4]; jne; mov eax,[ecx]; call [eax+4]`; `object->Release() == 0` (CIVCountedPointeeBase::Release returns the new
// count) emits `mov edx,[ecx+4]; dec edx; mov eax,edx; test eax,eax; mov [ecx+4],edx` there (0x007355F0 matches either way);
// the GetSubDef<T> load/dec/store shape above still comes out of this form (every landed DEF_CLASS_BASE row rechecked).
// The assignment shape (`cmp; test; dec [ecx+4]; jne; call [eax+4]; and [esi],0; inc [eax+4]`) is the out-of-line
// operator= rows (e.g. 0x00592844). SetDynamicCast<U>: FableWin.pdb pairs it with GFDebugPDynamicCast<CDefPointeeBase*,
// const T*> (a debug-only type check); release code is the plain assignment.
// Forced inline: retail never calls a CDefPointer member out of line (no relocation binding names one; the four
// out-of-line operator= bodies, e.g. 0x00592844, are unreferenced COMDATs), size-optimised TUs included (landed GetSubDef<T>
// rows 0x007BE88C / 0x007BE92E: plain `inline` is called out of line there, 112 vs 162 bytes); __forceinline reproduces that.
// ENullDef constructor (added 2026-10-31, owner request): FableWin.pdb's ??0?$CDefPointer@..@@QAE@W4ENullDef@@@Z (332
// instantiations) is the null constructor; no ??0..@@QAE@XZ default constructor exists in either PDB although classes
// default-construct CDefPointer members, so the enum parameter carries a default argument (inferred from that absence).
// The enumerator's name is in neither PDB name list: NULL_DEF is a placeholder spelling (naming queue), the enum's type
// name ENullDef is the PDB's. Retail bytes: `and/mov dword ptr [..], 0` — the body is `Object = 0`. Unproven: Reset's body.
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#error engine/CDefPointer.h is the retail def model: define FABLE_RETAIL_DEF_CLASS_BASE before including it
#else
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CDefPointeeBase.h"
#if defined(_MSC_VER)
#define FABLE_DEFPTR_INLINE __forceinline
#else
#define FABLE_DEFPTR_INLINE inline
#endif

enum ENullDef { NULL_DEF };                                          // W4ENullDef@@ (global); enumerator name unproven

#ifdef FABLE_RETAIL_CDEFPOINTER_ORIGINAL_COMPLETE_MEMBERS_PASS22
// Both original instantiated class records17 members; generated closures omitted.
// Inline-budget: retains existing retail CDefPointer policy. Plain-inline original chain
// and S100/200/400/800 trials a41..45 gave1342bytes/50loose hunks versusnative1393.
// No Assign helper appears in those records. Uninstantiated member-template absence is not inferred.
template <class T> class CDefPointer {
public:
 FABLE_FORCEINLINE CDefPointer(const CDefPointer& other) : Object(other.Object) { if(Object) Object->AddRef(); }
 CDefPointer(T* object);
 FABLE_FORCEINLINE CDefPointer(ENullDef = NULL_DEF) : Object(0) { }
 FABLE_FORCEINLINE ~CDefPointer() { Release(); }
 T& operator*() const;
 T* operator->() const;
 CDefPointer& operator=(const CDefPointer& other);
 bool IsNull() const { return Object==0; }
 T* Get() const;
 void Reset(T* object);
 void Swap(CDefPointer& other);
 FABLE_FORCEINLINE void Release() {
  if(Object) { Object->Release(); Object=0; }
 }
 unsigned long GetRefCount() const;
 CDefPointeeBase* InternalGetObject() const;
private:
 CDefPointeeBase* Object;
};
#else
template <class T> class CDefPointer {
public:
    FABLE_DEFPTR_INLINE CDefPointer(ENullDef = NULL_DEF) : Object(0) {}             // ??0..QAE@W4ENullDef@@@Z
    FABLE_DEFPTR_INLINE CDefPointer(const CDefPointer& other) : Object(other.Object) { if (Object) Object->AddRef(); }
    template <class U> FABLE_DEFPTR_INLINE CDefPointer(const CDefPointer<U>& other) : Object(other.InternalGetObject())
    {
        if (Object) Object->AddRef();
    }
#ifdef FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
    // Opt-in (wf2, row 0x009ADC90 CDefinitionManager::InstantiateDef): FableWin.pdb ??0?$CDefPointer@VCDefClassBase@@@@QAE@PAVCDefClassBase@@@Z
    // (0x030644A0), the constructor from a pointee. Inline in retail. It ADOPTS the pointer without counting it; two retail expansions
    // on a freshly allocated def show it: InstantiateDef (`mov esi,eax` at 0x009ADCD6, no `inc [esi+4]`; the only increment is the
    // record's copy at 0x009ADD4C, the handle's destructor is the decrement at 0x009ADDEA) and InstantiateSubDef 0x009ADAE0 (no
    // increment after 0x009ADB22; copies at 0x009ADB64 and 0x009ADC16, destructor at 0x009ADC25). A def is born with IVRefCount 1:
    // CResource::CResource 0x009FBEC0 stores 1 at +4 and the Alloc factories (CControlsDef::Alloc 0x00432180, CRegionScriptDef::Alloc
    // 0x00F29FA0) add nothing. The FableWin debug body is 356 bytes (debug-only work this release build does not show), so its
    // length proves nothing either way. A counted handle on an EXISTING pointee is the copy constructor, not this one: landed rows
    // whose local CDefPointer models count in a raw-pointer constructor must use the copy constructor when they move here.
#ifdef FABLE_RETAIL_SHIELD_CTOR_PASS29
    FABLE_DEFPTR_INLINE CDefPointer(T* object) : Object(const_cast<CDefPointeeBase*>(static_cast<const CDefPointeeBase*>(object))) { }
#else
    FABLE_DEFPTR_INLINE CDefPointer(T* object) : Object(object) { }
#endif
#endif
    FABLE_DEFPTR_INLINE ~CDefPointer() { Release(); }
    // Copy assignment (Codex pass 11 consolidation 2): retail reads other.Object again after the Release call --
    // 0x007355F0 SetCombatType `PCombatTypeDef=pcombat_type` (a const reference that may alias) emits `cmp ecx,[ebp]`,
    // the release, `mov [esi+28h],0`, then `mov eax,[ebp]` / `mov [esi+28h],eax` / `inc [eax+4]`. Assign(other.Object)
    // caches the pointer in a register across the Release call instead. Where `other` cannot alias (a local) the two
    // compile identically (every landed DEF_CLASS_BASE row rechecked).
    FABLE_DEFPTR_INLINE CDefPointer& operator=(const CDefPointer& other)
    {
        if (Object != other.Object) {
            Release();
            Object = other.Object;
            if (Object) Object->AddRef();
        }
        return *this;
    }
    template <class U> FABLE_DEFPTR_INLINE CDefPointer& operator=(const CDefPointer<U>& other) { Assign(other.InternalGetObject()); return *this; }
#ifdef FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
    // Nested opt-in (row 0x004093E0 repair 3; proven on 0x00410890 CDefinitionManager::GetDef<CConfigOptionsDefaultsDef>): the
    // release-build SetDynamicCast<U> is the copy-assignment body on the source handle, re-reading other's pointee after the
    // Release call like operator= above (retail `mov eax,[esp+8]` at 0x004108C4 and again after the AddRef at 0x004108D7);
    // Assign() caches it in a register instead (`mov esi,eax`). Same semantics.
    template <class U> FABLE_DEFPTR_INLINE void SetDynamicCast(const CDefPointer<U>& other)
    {
        if (Object != other.InternalGetObject()) {
            Release();
            Object = other.InternalGetObject();
            if (Object) Object->AddRef();
        }
    }
#else
    template <class U> FABLE_DEFPTR_INLINE void SetDynamicCast(const CDefPointer<U>& other) { Assign(other.InternalGetObject()); }
#endif
    CDefPointeeBase* InternalGetObject() const { return Object; }
    T* Get() const { return static_cast<T*>(Object); }
#ifdef FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
    // Original FableWin024d4e40 /024d4f30: after debug assertions both directly return Object, no Get call.
    T* operator->() const { return static_cast<T*>(Object); }
    T& operator*() const { return *static_cast<T*>(Object); }
#else
    T* operator->() const { return Get(); }
    T& operator*() const { return *Get(); }
#endif
    bool IsNull() const { return Object == 0; }
    unsigned long GetRefCount() const { return Object->GetRefCount(); }
#ifdef FABLE_RETAIL_CDEFPOINTER_RESET
    // Chunk 761 (row 0x00779CD0 ~CTCDExperienceOrb): FableWin.pdb ?Reset@?$CDefPointer@$$CBVCExperienceDef@@@@QAEXPBVCExperienceDef@@@Z
    // (one of the 18 Reset instantiations), inline in retail. The CIVCountedPointer::Reset body (chunk 737): Release() (its null test
    // holds the `mov [ptr],0`), then the new pointer stored unconditionally and AddRef'd when non-null; `Reset(0)` gives retail's
    // release block followed by a second `mov dword ptr [esi+0Ch],0` (0x00779CEA / 0x00779CF1). Needs T complete (a def class).
    FABLE_DEFPTR_INLINE void Reset(T* object)
    {
        Release();
        Object = const_cast<CDefPointeeBase*>(static_cast<const CDefPointeeBase*>(object));
        if (Object) Object->AddRef();
    }
#elif defined(FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT)
    // Per-row opt-in (P4B_R16A, coordinator ruling 4 of 2026-12-17): the ADOPTING Reset that the unreferenced out-of-line COMDAT
    // copies carry (FableWin.pdb ?Reset@?$CDefPointer@$$CBV<T>@@@@QAEXPBV<T>@@@Z, e.g. tc_physics_base 0x006B0F70): Release(), then
    // the new pointer stored with NO AddRef (45 bytes, byte-identical to the CIVCountedPointer adopt copies). Only the rows that
    // define the macro see this body; every other includer keeps the declaration below. Needs T complete (a def class).
    FABLE_DEFPTR_INLINE void Reset(T* object)
    {
        Release();
        Object = const_cast<CDefPointeeBase*>(static_cast<const CDefPointeeBase*>(object));
    }
#else
    void Reset(T*);                                                      // unproven body (FableWin ?Reset@..QAEXPBV..@Z)
#endif
#ifdef FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
    // Original debug 01cb41b0 calls the self-deleting CIVCountedPointeeBase release.
    FABLE_DEFPTR_INLINE void Release()
    {
        if(Object) {
            Object->Release();
            Object=0;
        }
    }
#elif defined(FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF)
    // Nested opt-in (chunk 853, row 0x0043A570 ~CPlayerGui): the release of a CDefPointer held in a STATIC (CPlayerGui::PGuiDef
    // 0x013B878C) reads the count through a reference on Object (`mov ebx,[eax+4]; mov ecx,eax; add eax,4; dec ebx; ...; mov [eax],ebx`,
    // 0x0043A587; the landed atexit destructor of the same static 0x01228B70 has the identical shape). The in-place form above gives
    // `dec dword ptr [ecx+4]` there. Same semantics.
    FABLE_DEFPTR_INLINE void Release()
    {
        if (Object) {
            CDefPointeeBase* object = Object;
            const unsigned long& count = Object->IVRefCount;
            --Object->IVRefCount;
            if (count == 0)
                object->Delete();
            Object = 0;
        }
    }
#elif defined(FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE)
    // Nested opt-in (agentSCR, rows 0x005C8459 / 0x005C9A95 CTCInventoryWeapons::ConstructScreen(PC); proven on 0x005C3180
    // GetActiveProjectileWeaponDamage too): the count is dropped through the pointee's own inline FableWin.pdb
    // ?Release@CIVCountedPointeeBase@@QBEJXZ on a fresh read of Object, the cached pointer only names the Delete target. Same bytes
    // as the in-place form for every release (`dec dword ptr [ecx+4] ; jne` / the temporary's `add eax,4 ; dec [eax] ; cmp [eax],0`),
    // but c2 then keeps a may-alias edge between a load through the def and the decrement: retail's
    // `mov eax,[esi+54h] ; dec dword ptr [esi+4] ; mov [ebp-8],eax` (0x005C3214, 0x005C8FAF: `damage = shot->HitThingDamage` before
    // the shot def's release); the in-place form schedules the decrement first. Same semantics.
    FABLE_DEFPTR_INLINE void Release()
    {
        if (Object) {
            CDefPointeeBase* object = Object;
            if (Object->Release() == 0)
                object->Delete();
            Object = 0;
        }
    }
#else
    FABLE_DEFPTR_INLINE void Release()
    {
        if (Object) {
            CDefPointeeBase* object = Object;
            if (--object->IVRefCount == 0)                              // Codex pass 11 consolidation 2: see Release note above
                object->Delete();
            Object = 0;
        }
    }
#endif
    CDefPointeeBase* Object;                                             // +0x00
private:
    FABLE_DEFPTR_INLINE void Assign(CDefPointeeBase* object)                                 // the inline body of operator= / SetDynamicCast
    {
        if (Object != object) {
            Release();
            Object = object;
            if (Object) Object->AddRef();
        }
    }
};
#endif
#ifdef FABLE_RETAIL_CDEFPOINTER_EQUAL
// Add-only opt-in (row 0x00738810 std::__find over CTCCombat::AbilityList): FableWin.pdb ??$?8$$CBVCMeleeCombatAbilityDef@@@@YI_NABV?$CDefPointer@
// $$CBVCMeleeCombatAbilityDef@@@@0@Z, the free template compare of two handles (__fastcall), inline in retail (0x00738829 `cmp [eax],esi`).
template<class T> inline bool FABLE_FASTCALL operator==(const CDefPointer<T>& first, const CDefPointer<T>& second) { return first.Object == second.Object; }
#endif
#ifdef FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
// Opt-in (row 0x00666850 CThingCreatureBase::GetPhonemeAnim), the _CDEFCLASSBASE_RELEASE_SIZE_BODY device for CDefPointer<const
// CCreatureDef>. Fidelity: scaffolding, not retail: a /O2 TU expands these members and emits speed-mode pick-any copies, while retail's
// linker kept the size-mode homes 0x00485015, 0x004854AF and 0x00485657. The default bodies (SetDynamicCast: the _REREAD body, as its
// home row sets). Not for a TU with an optimize pragma above this include.
class CCreatureDef; class CDefClassBase;
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> FABLE_DEFPTR_INLINE void CDefPointer<const CCreatureDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
}
template<> FABLE_DEFPTR_INLINE CDefPointer<const CCreatureDef>::~CDefPointer() { Release(); }
template<> template<> FABLE_DEFPTR_INLINE void CDefPointer<const CCreatureDef>::SetDynamicCast(const CDefPointer<const CDefClassBase>& other)
    {
        if (Object != other.InternalGetObject()) {
            Release();
            Object = other.InternalGetObject();
            if (Object) Object->AddRef();
        }
    }
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
#ifdef FABLE_RETAIL_TARGETED_WALK_HEROCOMBAT_HANDLE
// The original size-optimized hero-combat handle bodies survive in several landed owners.
class CHeroCombatDef;
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline bool CDefPointer<const CHeroCombatDef>::IsNull() const { return Object == 0; }
template<> inline void CDefPointer<const CHeroCombatDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
}
template<> inline CDefPointer<const CHeroCombatDef>::~CDefPointer() { Release(); }
#ifdef _MSC_VER
#pragma optimize("",on)
#endif

#endif
#ifdef FABLE_RETAIL_CDEFPOINTER_CRUMBLEDEF_RELEASE_SIZE_BODY
// Opt-in (row 0x007F1B70): the CDEFCLASSBASE_RELEASE_SIZE_BODY device below for CDefPointer<const CRumbleDef> (rule: one opt-in per T). Scaffolding for link
// determinism: a /O2 TU that compiles GetSubDef<CRumbleDef> emits pick-any copies of ?Release@?$CDefPointer@$$CBVCRumbleDef@@@@QAEXXZ (0x004D6B50) and
// ??1?$CDefPointer@$$CBVCRumbleDef@@@@QAE@XZ (0x004D9AF7), whose homes are 24-byte size-mode copies. Same bodies as the class above. No optimize
// pragma may be active in the row before this include.
class CRumbleDef;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline void CDefPointer<const CRumbleDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
}
template<> inline CDefPointer<const CRumbleDef>::~CDefPointer() { Release(); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFPOINTER_CTARGETINGDEF_RELEASE_SIZE_BODY
// Opt-in (rows 0x007F98E0 / 0x008039A0): the CDEFCLASSBASE_RELEASE_SIZE_BODY device below for CDefPointer<const CTargetingDef> (rule: one opt-in per T). Scaffolding for link
// determinism: a /O2 TU that compiles GetSubDef<CTargetingDef> emits pick-any copies of ?Release@?$CDefPointer@$$CBVCTargetingDef@@@@QAEXXZ (0x004D6954) and
// ??1?$CDefPointer@$$CBVCTargetingDef@@@@QAE@XZ (0x004D9947), whose homes are 24-byte size-mode copies. Same bodies as the class above. No optimize
// pragma may be active in the row before this include.
class CTargetingDef;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline void CDefPointer<const CTargetingDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
}
template<> inline CDefPointer<const CTargetingDef>::~CDefPointer() { Release(); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
// Opt-in (PLAN6 P2_GSD_2, 2026-12-18 coordinator ruling for GetSubDef<T> binders in the template body form; the NF357 per-type
// size-body device). Fidelity: scaffolding, not retail: it is for link determinism and makes no claim about retail's text. A /O2 TU
// that compiles CDefClassBase::GetSubDef<T> (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY) releases the manager's
// CDefPointer<CDefClassBase> temporary and emits its own pick-any copies of ?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ and
// ??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ (27 B each), while their homes 0x00485033 / 0x0048550C (rebuild/src/compiled/00/48/) are
// the 24-byte copies of a size TU (optimize("s", on), explicit instantiation). These explicit specializations are the default Release
// body and the destructor above, token for token, under optimize("s", on), as the CHeroCombatDef pair above, so the TU's COMDATs are
// the homes' bodies; callers still expand them. Ends with optimize("", on), which restores the command-line settings (VC7.1 has no
// push / pop for optimize), so a row that uses it must carry no optimize pragma before this include. Needs no use of
// CDefPointer<CDefClassBase>::Release before this point (define the macro before the first include of this header).
// The bodies are the default (in-place) Release and the plain destructor: not for a TU that also selects
// FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE / _RELEASE_COUNTREF / _RELEASE_POINTEE or _ORIGINAL_COMPLETE_MEMBERS_PASS22.
class CDefClassBase;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> FABLE_DEFPTR_INLINE void CDefPointer<CDefClassBase>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
}
template<> FABLE_DEFPTR_INLINE CDefPointer<CDefClassBase>::~CDefPointer() { Release(); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY
// Opt-in (row 0x008954A0): the CDEFCLASSBASE_RELEASE_SIZE_BODY device above for T = const CExpressionDef. Fidelity: scaffolding, not
// retail. The homes 0x004D69EC / 0x004D99BF are size-mode copies; a /O2 TU that releases a CDefPointer<const CExpressionDef> would emit its
// own 27-byte speed copies. Same bodies, same conditions (no optimize pragma before this include, default in-place Release).
class CExpressionDef;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> FABLE_DEFPTR_INLINE void CDefPointer<const CExpressionDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
}
template<> FABLE_DEFPTR_INLINE CDefPointer<const CExpressionDef>::~CDefPointer() { Release(); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFPOINTER_CBONUSITEMDEF_SETDYNAMICCAST_SIZE_BODY
// Add-only opt-in (rows 0x007E1EB0 / 0x007EDD60 / 0x007EDBE0 / 0x007ED870 / 0x00847BE0 and the home 0x007E1D30), same device and same conditions as the
// block above. Fidelity: scaffolding, not retail. A /O2 TU that compiles GetSubDef<CBonusItemDef> emits its own copy of
// ??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBVCBonusItemDef@@@@..; the home 0x00592EE3 is the 50-byte copy of a size TU with the re-reading
// body (FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD). This explicit specialization is that body under optimize("s", on); callers still expand it.
class CDefClassBase;
class CBonusItemDef;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> template<> FABLE_DEFPTR_INLINE void CDefPointer<const CBonusItemDef>::SetDynamicCast<const CDefClassBase>(const CDefPointer<const CDefClassBase>& other)
{
    if (Object != other.InternalGetObject()) {
        Release();
        Object = other.InternalGetObject();
        if (Object) Object->AddRef();
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
#ifdef FABLE_RETAIL_CDEFPOINTER_CAPPEARANCEMODIFIERDEF_SETDYNAMICCAST_SIZE_BODY
// Add-only opt-in (rows of FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY; home 0x00592E9E), same device and same conditions as the
// CBonusItemDef block above. Fidelity: scaffolding, not retail.
class CDefClassBase;
class CAppearanceModifierDef;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> template<> FABLE_DEFPTR_INLINE void CDefPointer<const CAppearanceModifierDef>::SetDynamicCast<const CDefClassBase>(const CDefPointer<const CDefClassBase>& other)
{
    if (Object != other.InternalGetObject()) {
        Release();
        Object = other.InternalGetObject();
        if (Object) Object->AddRef();
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
FABLE_STATIC_ASSERT_AT(180, sizeof(CDefPointer<CDefPointeeBase>) == 0x4);

#endif // FABLE_RETAIL_DEF_CLASS_BASE
#endif // FABLE_ENGINE_CDEFPOINTER_H
