// CTCHeroAttachableAppearanceModifiers::AddAppearanceModifierWithReplace(long defIndex) -- wear a modifier def, first removing what
// already covers its body areas; a type-0 modifier posts the cover-change messages (0x39/0x3A/0x3B) for its head, torso and
// leg areas; stamps the frame
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00706950, 444 bytes (+ int3 padding), `ret 4`.
// Leaf: ?AddAppearanceModifierWithReplace@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Callees: as the landed twin AddAppearanceModifier (0x00706880) -- CTCBase::GetDefinitionManager 0x006869D0, GetDef<CThingObjectDef> 0x0042B040,
// GetSubDef<CAppearanceModifierDef> 0x0057FF92, _M_insert_overflow 0x00708E40, PeekWorld() 0x00686A80, CWorld::GetFrame
// 0x0049D870 -- plus RemoveAppearanceModifiersCoveringBodyArea 0x007066A0, GetWorld() 0x00686A70 and
// CMessageEventManager::AddMessage 0x00687540; CMainGameComponent::GetConstantFPS() 0x01375550.
// Shape: the twin's body (same-TU stand-ins, by-hand releases); each message is its own block with a named zero position and a
// named `CWorld* world = &GetWorld();` so the zero stores and the GetWorld call precede the argument pushes and the manager is
// read `mov ecx,[eax+60h]` just before the call (an inline `GetWorld().MessageEventManager->AddMessage(...)` pushes first).
// Layout: local model like the twin -- engine/CTCHeroAttachableAppearanceModifiers.h carries the 16-byte PDB containers;
// retail CAppearanceModifierDef body-area bits +0x40, type +0x50.
// B_SH_VECOVF_POD (2026-12-22): the vector is the shared STLport one, so the growth call binds the home by its name. Bytes unchanged.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"

template<class T> class CDefPointer {
public:
    T* Object;
    CDefPointer() : Object(0) {}
    ~CDefPointer()
    {
        if (Object && --Object->RefCount == 0)
            Object->Destroy();
    }
    T* operator->() const { return Object; }
};

// agentNF15: the hand-released out slots are dtor-less specialisations of CDefPointer (Ego_r.pdb CDefPointer<const T>),
//   replacing the invented CDefPointer (the landed agentNF14 idiom).
class CThingObjectDef; class CAppearanceModifierDef;
template<> class CDefPointer<const CThingObjectDef> { public:
    const CThingObjectDef* Object;
    CDefPointer() : Object(0) {}
};
template<> class CDefPointer<const CAppearanceModifierDef> { public:
    const CAppearanceModifierDef* Object;
    CDefPointer() : Object(0) {}
};

class CDefClassBase {
public:
    virtual void v00();
    virtual void Destroy() const;                   // slot 1
    mutable long RefCount;                          // +0x04
    template<class T> bool GetSubDef(CDefPointer<const T>* out) const;   // 0x0057FF92 for CAppearanceModifierDef
};
class CAppearanceModifierDef : public CDefClassBase {
public:
    unsigned char _pad08[0x40 - 0x08];
    unsigned long BodyAreasCovered;                 // +0x40 (bit 4, bit 7, bit 8 -> messages 0x39, 0x3A, 0x3B)
    unsigned char _pad44[0x50 - 0x44];
    long Type;                                      // +0x50 EHeroAttachableAppearanceModifierType
};
class CThingObjectDef : public CDefClassBase { };

class CDefinitionManager {
public:
    template<class T> bool GetDef(long index, CDefPointer<const T>* out) const;   // 0x0042B040 for CThingObjectDef
};
class CGameDefinitionManager : public CDefinitionManager { };

#include "engine/C3DVector.h"
// Name fix (naming agent NF21, 2026-11-11): AddMessage 0x00687540 is ?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@
//   W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z (Ego_r.pdb / FableWin.pdb): shared header (CThing_Retail /
//   CMessageEvent_Retail stand-ins dropped).
#include "rebuild_abi.h"
#include "engine/CMessageEventManager.h"
class CWorld { public:
    unsigned char _pad00[0x60];
    CMessageEventManager* MessageEventManager;      // +0x60
    static long __fastcall GetFrame();                    // 0x0049D870
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

class CThing;
class CTCBase { public:
    virtual ~CTCBase();                                           // slot 0 (0x00686830)
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0 (Ego_r.pdb CTCBase, protected)
    CWorld& GetWorld() const;                       // 0x00686A70 (Ego_r.pdb CTCBase, protected)
    const CWorld& PeekWorld() const;                // 0x00686A80 (Ego_r.pdb CTCBase, protected)
};
class CTCHeroAttachableAppearanceModifiers : public CTCBase {
public:
    class CModifierEntry { public:                  // 8 bytes, as in engine/CTCHeroAttachableAppearanceModifiers.h
        long DefIndex;                              // +0x00 global def index
        bool Rendered;                              // +0x04
        CModifierEntry(long defIndex, bool rendered) : DefIndex(defIndex), Rendered(rendered) {}
    };
    CThing* ParentThing;                            // +0x04 (CTCBase)
    unsigned char _pad08[0x10 - 0x08];
    unsigned long FrameLastChanged;                 // +0x10
    unsigned char Changed : 1;                      // +0x14 bit 0
    unsigned char RecreatePrimitives : 1;
    unsigned char AppearanceModifiersLoaded : 1;
    unsigned char _pad15[0x30 - 0x15];
    std::vector<std::vector<CModifierEntry> > AppearanceModifiers;   // +0x30
    void RemoveAppearanceModifiersCoveringBodyArea(unsigned long bodyAreas, long type);   // 0x007066A0
    void AddAppearanceModifierWithReplace(long defIndex);
};

void* FindDef_0042b040(long index);
void* FindSubDef_0057ff92(const void* def);
#pragma auto_inline(off)
template<class T> __declspec(noinline) bool CDefinitionManager::GetDef(long index, CDefPointer<const T>* out) const
{
    T* def = (T*)FindDef_0042b040(index);
    if (!def)
        return false;
    ++def->RefCount;
    out->Object = def;
    return true;
}
template<class T> __declspec(noinline) bool CDefClassBase::GetSubDef(CDefPointer<const T>* out) const
{
    T* def = (T*)FindSubDef_0057ff92(this);
    if (!def)
        return false;
    ++def->RefCount;
    out->Object = def;
    return true;
}
#pragma auto_inline(on)
void CTCHeroAttachableAppearanceModifiers::AddAppearanceModifierWithReplace(long defIndex)
{
    CDefPointer<const CThingObjectDef> thingOut;
    CDefPointer<const CAppearanceModifierDef> appearanceOut;
    if (GetDefinitionManager().GetDef(defIndex, &thingOut) && thingOut.Object->GetSubDef(&appearanceOut)) {
        const CAppearanceModifierDef* appearance = appearanceOut.Object;
        RemoveAppearanceModifiersCoveringBodyArea(appearance->BodyAreasCovered, appearance->Type);
        AppearanceModifiers[appearance->Type].push_back(CModifierEntry(defIndex, true));
        Changed = true;
        if (appearance->Type == 0) {
            if (appearance->BodyAreasCovered & 0x10) {
                C3DVector position(0.0f, 0.0f, 0.0f);
                CWorld* world = &GetWorld();
                world->MessageEventManager->AddMessage(MESSAGE_EVENT_HAIR_TYPE_CHANGED, CMainGameComponent::GetConstantFPS(), position, 0, 0, 0, 0, defIndex);
            }
            if (appearance->BodyAreasCovered & 0x80) {
                C3DVector position(0.0f, 0.0f, 0.0f);
                CWorld* world = &GetWorld();
                world->MessageEventManager->AddMessage(MESSAGE_EVENT_BEARD_TYPE_CHANGED, CMainGameComponent::GetConstantFPS(), position, 0, 0, 0, 0, defIndex);
            }
            if (appearance->BodyAreasCovered & 0x100) {
                C3DVector position(0.0f, 0.0f, 0.0f);
                CWorld* world = &GetWorld();
                world->MessageEventManager->AddMessage(MESSAGE_EVENT_MOUSTACHE_TYPE_CHANGED, CMainGameComponent::GetConstantFPS(), position, 0, 0, 0, 0, defIndex);
            }
        }
    }
    FrameLastChanged = PeekWorld().GetFrame();
    if (appearanceOut.Object && --appearanceOut.Object->RefCount == 0)
        appearanceOut.Object->Destroy();
    if (thingOut.Object && --thingOut.Object->RefCount == 0)
        thingOut.Object->Destroy();
}
