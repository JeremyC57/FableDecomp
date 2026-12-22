// CTCHeroAttachableAppearanceModifiers::AddAppearanceModifier(long defIndex) -- append a modifier def to the worn list of its appearance type, flag the change and stamp the frame
// Leaf: ?AddAppearanceModifier@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00706880, length 200 bytes (+ int3 padding). __fastcall, `ret 4`.
//         Ego_r.pdb: `?AddAppearanceModifier@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z`.
// Callees: CTCBase::GetDefinitionManager() const @ 0x006869D0, CDefinitionManager::GetDef<CThingObjectDef>(long, CDefPointer<const
//          T>*) const @ 0x0042B040, CDefClassBase::GetSubDef<CAppearanceModifierDef>(CDefPointer<const T>*) const @ 0x0057FF92,
//          vector<CModifierEntry>::_M_insert_overflow(pos, const T&, const __true_type&, size_type, bool) @ 0x00708E40,
//          CTCBase::PeekWorld() const @ 0x00686A80, CWorld::GetWorldFrame (static) @ 0x0049D870, the defs' virtual slot 1.
// Shape: two plain def out slots (thing first, then appearance: the zero stores go out in that order), the lookups
//        chained in one condition (GetDef && GetSubDef) and both defs released by hand through the slots; the entry
//        {defIndex, true} is a temporary built before the inline STLport push_back (placement copy when there is room,
//        else _M_insert_overflow with the empty tag homed in the dead argument slot); one ebx 1 serves the flag byte,
//        both overflow constants and `Changed |= 1`. Same-TU stand-in bodies above the function for GetDef / GetSubDef
//        (COMDAT template instances) and _M_insert_overflow (0x00708E40): with declarations only VC7.1 gives the entry
//        temporary its own frame word instead of the dead thing-def slot, and the registers rotate.
// Layout: local model -- engine/CTCHeroAttachableAppearanceModifiers.h carries the 16-byte PDB containers; retail
//         FrameLastChanged +0x10, Changed +0x14 bit 0, AppearanceModifiers +0x30; retail CAppearanceModifierDef type +0x50.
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
    unsigned char _pad08[0x50 - 0x08];
    long Type;                                      // +0x50 EHeroAttachableAppearanceModifierType
};
class CThingObjectDef : public CDefClassBase { };

class CDefinitionManager {
public:
    template<class T> bool GetDef(long index, CDefPointer<const T>* out) const;   // 0x0042B040 for CThingObjectDef
};
class CGameDefinitionManager : public CDefinitionManager { };

class CWorld { public:
    static long __fastcall GetFrame();                    // 0x0049D870
};

class CThing;
class CTCBase
{
public:
    virtual void v00();
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
    const CWorld& PeekWorld() const;   // 0x00686A80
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
    void AddAppearanceModifier(long defIndex);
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
void CTCHeroAttachableAppearanceModifiers::AddAppearanceModifier(long defIndex)
{
    CDefPointer<const CThingObjectDef> thingOut;
    CDefPointer<const CAppearanceModifierDef> appearanceOut;
    if (GetDefinitionManager().GetDef(defIndex, &thingOut) && thingOut.Object->GetSubDef(&appearanceOut)) {
        AppearanceModifiers[appearanceOut.Object->Type].push_back(CModifierEntry(defIndex, true));
        Changed = true;
    }
    FrameLastChanged = PeekWorld().GetFrame();
    if (appearanceOut.Object && --appearanceOut.Object->RefCount == 0)
        appearanceOut.Object->Destroy();
    if (thingOut.Object && --thingOut.Object->RefCount == 0)
        thingOut.Object->Destroy();
}
