// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVEATTACHMENTMANAGER
#ifndef FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT
#endif
#ifndef FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER
#endif
#endif
#ifndef FABLE_ENGINE_CENGINEPRIMITIVEATTACHMENTMANAGER_H
#define FABLE_ENGINE_CENGINEPRIMITIVEATTACHMENTMANAGER_H
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER
// Retail branch (chunk 731, 2026-11-03): RTTI .?AVCEnginePrimitiveAttachmentManager@@ (vtable 0x012A1A78) : CBaseClassNonCopyable (+0x0), CEngineComponent (+0x4); sizeof 0x14 from
// CEngine::Initialise 0x00B26360 (`new` of 0x14 bytes before the constructor call). Constructor ??0CEnginePrimitiveAttachmentManager@@QAE@XZ 0x00B39F30 and
// the PeekSceneFilterFlags override (?PeekSceneFilterFlags@CEnginePrimitiveAttachmentManager@@UBEKXZ): Ego_r.pdb / FableWin.pdb. Own members are
// not modelled yet (one opaque block; the generated Ego_r model below lists their names).
#ifndef FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT
#endif
#include "rebuild_abi.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CEngineComponent.h"
class CEngineInit;
class CEngineCamera;
template<class T>class CArray;
class C3DBoundingSphere;
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER_LIST
// Nested opt-in (chunk 770, row 0x00B39F70 ~CEnginePrimitiveAttachmentManager): the AttachedPrimitives member typed as its Ego_r.pdb
// list<CEngineInternalAttachedPrimitiveInfo> (STLport 4 bytes at +0x10; _List_base::clear out of line at 0x00B3A760, the sentinel
// freed with free 0x00BFEA14) and the user-declared virtual destructor (FableWin.pdb ??1CEnginePrimitiveAttachmentManager@@UAE@XZ).
// CEngineInternalAttachedPrimitiveInfo (Ego_r.pdb, 12 bytes): CBaseClass vptr +0, CEnginePrimitiveHandle PrimitiveHandle +4 (8 bytes,
// opaque here), virtual ??1CEngineInternalAttachedPrimitiveInfo@@UAE@XZ.
#include "engine/CBaseClass.h"
#include "stlport/fable_containers.h"
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER_UPDATE
#include "engine/CEngineInternalAttachedPrimitive.h"
#include "engine/C3DBoundingSphere.h"
class CEngineInternalAttachedPrimitiveInfo : public CBaseClass {
public:
 virtual ~CEngineInternalAttachedPrimitiveInfo();
 bool IsAlive()const{return PrimitiveHandle.GetReferenceCount()>1;}
 CEngineInternalAttachedPrimitive& GetPrimitive(){return static_cast<CEngineInternalAttachedPrimitive&>(PrimitiveHandle.GetData());}
 bool GetOuterBoundingSphere(C3DBoundingSphere&,float);
 CEnginePrimitiveHandle PrimitiveHandle;
};
#else
class CEngineInternalAttachedPrimitiveInfo : public CBaseClass {
public:
    virtual ~CEngineInternalAttachedPrimitiveInfo();
    unsigned char PrimitiveHandle[0x8];         // +0x04 CEnginePrimitiveHandle
};
#endif
#endif
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVEATTACHMENTMANAGER
class CEngineComponentParams;
#endif
class CEnginePrimitiveAttachmentManager : public CBaseClassNonCopyable, public CEngineComponent {
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVEATTACHMENTMANAGER
public:
    virtual void FrameStart(const CEngineComponentParams&);                                                                  // slot 1 of the CEngineComponent table 0x00B3A110
private:
#endif
public:
#if defined(FABLE_RETAIL_ENGINE_LOADSCENE_PASS30) && !defined(FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER_UPDATE)
    void UpdateSceneForPreload();
#endif
#ifdef FABLE_RETAIL_ENGINE_ATTACHED_PRIMITIVE_PASS30
    void SetAttachedPrimitive(class CEnginePrimitiveHandle&, const class CEnginePrimitive&, const class CEnginePrimitiveAttachmentInfo&, const class CEnginePrimitiveHandle&, long, unsigned long);
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER_UPDATE
    void UpdatePrimitives(const CArray<CEngineCamera*>&,float);
    void UpdateSceneForPreload();
#ifndef FABLE_RETAIL_VT_CENGINEPRIMITIVEATTACHMENTMANAGER
    virtual void FrameStart(const CEngineComponentParams&);
#endif
    typedef std::list<CEngineInternalAttachedPrimitiveInfo> TAttachedPrimitiveList;
#endif
    CEnginePrimitiveAttachmentManager();       // 0x00B39F30 ??0CEnginePrimitiveAttachmentManager@@QAE@XZ
    virtual unsigned long PeekSceneFilterFlags() const;
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER_LIST
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER_DTOR_INLINE
    // Opt-in (row 0x00B39F30): the empty body in the class, as the deleting destructor 0x00B3ADC0 has it expanded (needs FABLE_RETAIL_PERSONAL_SCRIPT_LIST_DTOR_PASS26 and FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST); off by default.
    FABLE_FORCEINLINE virtual ~CEnginePrimitiveAttachmentManager() { }
#else
    virtual ~CEnginePrimitiveAttachmentManager();   // 0x00B39F70
#endif
private:
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER_UPDATE
    bool IsVisible(const C3DBoundingSphere&,float,const CArray<CEngineCamera*>&)const;
#endif
    std::list<CEngineInternalAttachedPrimitiveInfo> AttachedPrimitives;   // +0x10
#else
private:
    unsigned char _pad_0x10[0x4];               // +0x10 members not modelled yet (Ego_r.pdb names; retail STLport sizes)
#endif
};
FABLE_STATIC_ASSERT_AT(67, sizeof(CEnginePrimitiveAttachmentManager) == 0x14);
#else // generated flattened Ego_r layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CEnginePrimitiveAttachmentManager = 0x1c.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CEnginePrimitiveAttachmentManager = 0x14.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
class CEnginePrimitiveAttachmentManager {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    unsigned char _pad_0x0c[0x4];                            // +0x0c
    unsigned char AttachedPrimitives[0x4];                   // +0x10 list<CEngineInternalAttachedPrimitiveInfo,std::allocator<CEngineInternalAttachedPrimitiveInfo>_>
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(89, sizeof(CEnginePrimitiveAttachmentManager) == 0x14);
FABLE_STATIC_ASSERT_AT(90, offsetof(CEnginePrimitiveAttachmentManager, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(91, offsetof(CEnginePrimitiveAttachmentManager, AttachedPrimitives) == 0x10);

#endif // FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER
#endif // FABLE_ENGINE_CENGINEPRIMITIVEATTACHMENTMANAGER_H
