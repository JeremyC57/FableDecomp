#ifndef FABLE_ENGINE_CCLASSFACTORY_H
#define FABLE_ENGINE_CCLASSFACTORY_H
#ifdef FABLE_RETAIL_CCLASSFACTORY
// Retail opt-in (Codex pass 11 consolidation 2, merged with retry11a row 0x00520670): the polymorphic retail CClassFactory :
// CBaseClassNonCopyable (vptr +0), the base of CThingManager; original
// ClassTypeInfo vector12, two counters, ClassList list4, full size28.
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CClassTypeInfo.h"
class CClassTypeInit;
class CClass;
#ifdef FABLE_RETAIL_CCLASSFACTORY_ALLOCATECLASS
class CCharString;                                                      // chunk 846: AllocateClass's parameter
#endif
class CClassFactory : public CBaseClassNonCopyable {
protected:
    CClassFactory(unsigned char);
    virtual ~CClassFactory();
    virtual void AddNewClassType(const CClassTypeInit&);
    virtual void OnCreateClass(CClass&);
    virtual void OnDeleteClass(CClass&);
#ifdef FABLE_RETAIL_CCLASSFACTORY_VALIDATE
public:
    // Opt-in (NF435, row 0x006E72A0 CGameScriptInterface::Validate): Ego_r.pdb / FableWin.pdb ?Validate@CClassFactory@@QAEXXZ (public), out of line
    // in retail at 0x00A36FE0 (the row's tail-jump target after CWorld slot 3 GetThingManager; FableWin's /Od body calls it). Declaration only.
    void Validate();                                                    // 0x00A36FE0
protected:
#endif
#ifdef FABLE_RETAIL_CCLASSFACTORY_MOVEALLOCATEDCLASS
public:
    // NF62 opt-in (2026-11-17, row 0x004CA010 CThing::ConstructFromParams): Ego_r.pdb ?MoveAllocatedClassInLists@CClassFactory@@QAEXAAVCClass@@J_N@Z
    // (public), retail 0x00A37300: Ego_r donor order RegisterAllocatedClass 0x00B76980 / CClass::CClass 0x00B76B50 / MoveAllocatedClassInLists
    // 0x00B76BB0 / ~CClassFactory 0x00B76BE0 = retail 0x00A371F0 / 0x00A372D0 / 0x00A37300 / 0x00A37360, and the call
    // (`push flag ; push type ; push this ; mov ecx,manager ; call`) is that signature. The landed self row spells it ReregisterAllocatedClass
    // (descriptive): NAME_FIXES. Declaration only.
    void MoveAllocatedClassInLists(CClass& item, long type, bool flag);   // 0x00A37300
protected:
#endif
#ifdef FABLE_RETAIL_CCLASSFACTORY_ALLOCATECLASS
public:
    // Retail opt-in (chunk 846, row 0x0051FD80): Ego_r.pdb ?AllocateClass@CClassFactory@@QAEPAVCClass@@ABVCCharString@@@Z (public, out of
    // line at 0x00A371C0, landed under that spelling; LoadSingleThing `push eax ; mov ecx,ebx ; call 0A371C0h`). Declaration only.
    CClass* AllocateClass(const CCharString&);                          // 0x00A371C0
protected:
#endif
#ifdef FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS
    // Opt-in (egod e14, row 0x0051EA30 CThingManager::FillRenderListsWithAllEntities): Ego_r.pdb / FableWin.pdb
    // ?GetTypeName@CClassFactory@@QBEABVCCharString@@K@Z (public), ?IsClassTypeRegistered@CClassFactory@@IBE_NK@Z and
    // ?GetTypeList@CClassFactory@@IAEAAV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@K@Z (protected); no out-of-line retail copy (the
    // row reads ClassTypeInfo[type].Used / .TypeList in place, 0x0051EA43 / 0x0051EA54). Bodies: the ClassTypeInfo element's members.
public:
    const CCharString& GetTypeName(unsigned long type) const { return ClassTypeInfo[type].Name; }
protected:
    bool IsClassTypeRegistered(unsigned long type) const { return ClassTypeInfo[type].Used; }
    std::list<CClass*>& GetTypeList(unsigned long type) { return ClassTypeInfo[type].TypeList; }
#endif
#ifdef FABLE_RETAIL_CCLASSFACTORY_CANALLOCATECLASSINFO
public:
    // Opt-in (agent BEH11, 2026-12-06, run rsT row 0x00A36F70 + binders 0x004C7380 / 0x004CA1D0; R522-7: the rows used a local CClassFactory):
    // Ego_r.pdb + FableWin.pdb ?CanAllocateClassInfo@CClassFactory@@QBE_N_N@Z (public const, not marked inline in FableWin; retail 0x00A36F70
    // `mov al,1 ; ret 4`, called by Ego_r's ??2CThing@@KIPAXI_N@Z). Declaration only; no layout change.
    bool CanAllocateClassInfo(bool flag) const;                         // 0x00A36F70
protected:
#endif
#ifdef FABLE_RETAIL_CCLASSFACTORY_REGISTERALLOCATEDCLASS
    // Opt-in (agent BEH15, row 0x00A372D0 CClass::CClass): Ego_r.pdb + FableWin.pdb ?RegisterAllocatedClass@CClassFactory@@IAEXAAVCClass@@J_N@Z
    // (protected), retail 0x00A371F0 (landed under that spelling). CClass's ctor calls it (`push local ; push type ; push this ; call`), so
    // CClass is a friend of CClassFactory (access only). Declarations only; no layout change.
    friend class CClass;
    void RegisterAllocatedClass(CClass&, long, bool);                  // 0x00A371F0
#endif
    std::vector<CClassTypeInfo> ClassTypeInfo;                          // +4 (header wave 2026-11-03: typed for row 0x00522A20, ClassTypeInfo.size())
    unsigned long MaxClassTypeID;
    unsigned long NoAllocatedClasses;
#ifdef FABLE_RETAIL_CCLASSFACTORY_CLASSLIST
    // Opt-in (row 0x00523CF0 CThingManager::RuntimeSaveGamePersistentEntitiesInLoadedMaps): Ego_r.pdb ClassList is std::list<CClass*>
    // (STLport 4.6: one node pointer, same 4 bytes); the row walks it (`mov ecx,[edi+18h] ; mov eax,[ecx]`).
    std::list<CClass*> ClassList;                                       // +18
#ifdef FABLE_RETAIL_CCLASSFACTORY_GETCLASSLIST
    // Opt-in (agent BEH53, row 0x005252B0 CThingManager::SaveThingsOnLevelReadyForUnloading): FableWin.pdb (one PDB)
    // ?GetClassList@CClassFactory@@IAEAAV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ (protected; FableWin 0x01D317F0, called
    // once at 0x01D31EAD); inline in retail (the row reads +0x18 in place, 0x005252BE). Body only: no layout change.
    std::list<CClass*>& GetClassList() { return ClassList; }
#endif
#else
    unsigned long ClassList[1]; // std::list<CClass*> +18
#endif
};
FABLE_STATIC_ASSERT_AT(39, sizeof(CClassFactory)==28);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CClassFactory = 0x28.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CClassFactory = 0x1c.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
class CClassFactory {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char ClassTypeInfo[0xc];                        // +0x04 vector<CClassTypeInfo,std::allocator<CClassTypeInfo>_>
    unsigned long MaxClassTypeID;                            // +0x10
    unsigned long NoAllocatedClasses;                        // +0x14
    unsigned char ClassList[0x4];                            // +0x18 list<CClass_*,std::allocator<CClass_*>_>
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(61, sizeof(CClassFactory) == 0x1c);
FABLE_STATIC_ASSERT_AT(62, offsetof(CClassFactory, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(63, offsetof(CClassFactory, ClassTypeInfo) == 0x4);
FABLE_STATIC_ASSERT_AT(64, offsetof(CClassFactory, MaxClassTypeID) == 0x10);
FABLE_STATIC_ASSERT_AT(65, offsetof(CClassFactory, NoAllocatedClasses) == 0x14);
FABLE_STATIC_ASSERT_AT(66, offsetof(CClassFactory, ClassList) == 0x18);

#endif // FABLE_RETAIL_CCLASSFACTORY
#endif // FABLE_ENGINE_CCLASSFACTORY_H
