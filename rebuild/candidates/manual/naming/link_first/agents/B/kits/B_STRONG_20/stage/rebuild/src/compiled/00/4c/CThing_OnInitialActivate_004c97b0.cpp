// CThing::OnInitialActivate() -- tell the quest manager, advance the initialisation stage, activate every component, and join the render list if drawable
// Leaf: ?OnInitialActivate@CThing@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pThingManager (0x013B8A1C) is the private static CThing::PCurrentThingManager, read through the inline
//   static accessor GetPCurrentThingManager() as retail code outside CThing does (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pQuestManager (0x013B89FC) is the private static CCountedPointer<CQuestManager>
//   CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C97B0, 137 bytes (+7 int3). __fastcall virtual (CThing vtable 0x01239ABC slot 10), `ret`.
// Callees: CQuestManager::OnActivateEntity(CThing*) 0x004AFA60 on the global 0x013B89FC; the component vector's copy ctor
//          0x004CC290 (catalog "Vector_CopyFrom"); each component's CTCBase::OnInitialActivate (slot 6, +0x18); CThing slot 27
//          (+0x6C) DrawIsDrawable(); CThingManager::AddToRenderList(CThing*) 0x0051DF80 on the global 0x013B8A1C; free
//          0x00BFEA14 (the copy's storage).
// Shape: InitialisationStage (uchar:3 at +0x94) ++ (`inc cl ; xor ; and 7 ; xor`); the Components vector is COPIED into a local
//        (components may be added/removed during activation) and walked with a plain begin()/end() loop; a component flagged
//        ToBeRemoved (CTCBase +0x08) is skipped; the local's inline dtor frees the storage. The copy ctor is a template
//        instantiation in retail's TU, so VC7.1 sees that the local does not escape: begin stays in ebp across the virtual
//        calls (reused for the free) and end in ebx. The same-TU stand-in below sets the members itself to reproduce that.
// Layout: retail CThing = Ego_r.pdb - 0x10: Components +0x44 (12-byte STLport vector of {type, CTCBase*}), flag byte +0x94.
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x004CC290 is called under the home row's own name.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
class CThing;
class CTCBase {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void OnInitialActivate();            // slot 6 (+0x18)
    CThing* ParentThing;                         // +0x04
    bool ToBeRemoved;                            // +0x08
    bool IsInGlobalUpdateTCs;                    // +0x09
};
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CQuestManager
    static CCountedPointer<T> PClass;                                // 0x013B89FC ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@SIAAVCQuestManager@@XZ (inline)
};
class CQuestManager { public:
    void OnActivateEntity(CThing& thing);        // 0x004AFA60 (Ego_r / FableWin ?OnActivateEntity@CQuestManager@@QAEXAAVCThing@@@Z)
};
class CThingManager { public:
    void AddToRenderList(CThing& thing);         // 0x0051DF80
};
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;   // both PDBs: CThing::Components
class CThing {
private:
    static CThingManager* PCurrentThingManager;      // 0x013B8A1C ?PCurrentThingManager@CThing@@0PAVCThingManager@@A (private static)
public:
    static CThingManager* __fastcall GetPCurrentThingManager() { return PCurrentThingManager; }   // Ego_r / FableWin ?GetPCurrentThingManager@CThing@@SIPAVCThingManager@@XZ (inline)
private:
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void OnInitialActivate();            // slot 10
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual bool DrawIsDrawable() const;         // slot 27 (+0x6c)
    unsigned char _pad04[0x44 - 0x04];
    CInterfaceMap Components;                 // +0x44
    unsigned char _pad54[0x94 - 0x54];
    unsigned char InitialisationStage : 3;       // +0x94
};
void CThing::OnInitialActivate()
{
    CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().OnActivateEntity(*this);
    InitialisationStage++;
    CInterfaceMap components(Components);
    for (CInterfaceMap::value_type* it = components.begin(); it != components.end(); ++it) {
        CTCBase* component = it->second;
        if (!component->ToBeRemoved)
            component->OnInitialActivate();
    }
    if (DrawIsDrawable())
        CThing::GetPCurrentThingManager()->AddToRenderList(*this);
}
