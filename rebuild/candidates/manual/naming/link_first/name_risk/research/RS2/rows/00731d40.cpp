// CTCSpotLight::CTCSpotLight(CThing* thing) -- CTCBase(thing) + the graphic-appearance component base, light info/def/primitive cleared, flicker factors 1.0, then register with the owner's graphic appearance
// Leaf: ??0CTCSpotLight@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCSpotLight@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00731D40, length 108 bytes (`ret 4`). Vtables (rtti-vtables.tsv): CTCSpotLight primary
// 0x01266FBC, CTCSpotLight's NGraphicAppearance::CAGraphicAppearanceComponent side 0x01266FA4 at +0xC; the component base's own
// vtable 0x0125A170 is stored first by its inline ctor (same as the landed CTCLight ctor 0x00640F00).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800 (catalog "CEngineSubPrimitive2DClockSprite" is propagated),
// NGraphicAppearance::CTCGraphicAppearance::RegisterComponent @ 0x004BD390 (owner +0x64, passed the +0xC subobject; catalog
// "DoubleLinkedListInsertNode" is propagated); the def release is the inline CDefPointer reset (pointee vtable slot 1 = Destroy).
// Layout (retail = PDB CTCSpotLight 0x2C, engine/CTCSpotLight.h): CAGraphicAppearanceComponent +0x0C, PLightInfo (CCountedPointer
// <CSpotLightInfo>) +0x10/+0x14, PLightDef (CDefPointer<const CSpotLightDef>) +0x18, Overridden +0x1C, LightPrimitive +0x20,
// AccumilativeFlickerFactor +0x24, OldAccumilativeFlickerFactor +0x28. The header's flattened pads cannot carry the two bases, so this
// is a local model with the same offsets.
// Shape: PLightInfo/PLightDef in the init list; the rest are body assignments in retail store order (`Accum = Old = 1.0f` stores
// +0x28 first), then `PLightDef = CDefPointer()` -- the inline operator= releases the old def through a pointer local (null test, `dec [ecx+4] ; jne`, slot 1; the member form re-reads),
// zeroes it inside the test and stores the new (null) object again.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x004BD390 ?RegisterComponent@CTCGraphicAppearance@NGraphicAppearance@@QAEXAAVCAGraphicAppearanceComponent@2@@Z (was ?RegisterComponent@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAVCAGraphicAppearanceComponent@2@@Z)
namespace NGraphicAppearance {
class CPrimitive;
class CAGraphicAppearanceComponent;
class CTCGraphicAppearance { public:
    void RegisterComponent(NGraphicAppearance::CAGraphicAppearanceComponent&);   // 0x004BD390
};
class CAGraphicAppearanceComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &) = 0;
    virtual void OnAppearanceClear() = 0;
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
    virtual void GetTexturesUsed(std::vector<long,std::allocator<long> > &) const;
    virtual bool IsAppearanceSentEveryRenderFrame();
 public:               // vtable 0x0125A170
    CAGraphicAppearanceComponent() { }
};
}
class CThing { public:
    unsigned char _pad00[0x64];
    NGraphicAppearance::CTCGraphicAppearance* PTCGraphicAppearance;   // +0x64
};
class CDefPointeeBase { public:
    virtual void v00();
    virtual void Destroy();                         // slot 1
    long RefCount;                                  // +0x04
};
template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) { }
    CDefPointer& operator=(const CDefPointer& other)
    {
        if (T* old = Object) {
            if (--old->RefCount == 0)
                old->Destroy();
            Object = 0;
        }
        Object = other.Object;
        return *this;
    }
};
class CSpotLightDef : public CDefPointeeBase { public: };
struct CSpotLightInfo;
class CTCSpotLight : public CTCBase, public NGraphicAppearance::CAGraphicAppearanceComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCSpotLight();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void OnAppearanceClear();
    virtual void EditorDrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void OnCreate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
 public:   // vtables 0x01266FBC / 0x01266FA4
    CCountedPointer<CSpotLightInfo>  PLightInfo;            // +0x10
    CDefPointer<CSpotLightDef>       PLightDef;             // +0x18
    bool  Overridden;                                       // +0x1c
    NGraphicAppearance::CPrimitive* LightPrimitive;         // +0x20
    float AccumilativeFlickerFactor;                        // +0x24
    float OldAccumilativeFlickerFactor;                     // +0x28
    CTCSpotLight(CThing& thing);
};

CTCSpotLight::CTCSpotLight(CThing& thing)
    : CTCBase(thing)
{
    AccumilativeFlickerFactor = OldAccumilativeFlickerFactor = 1.0f;
    LightPrimitive = 0;
    Overridden = false;
    PLightDef = CDefPointer<CSpotLightDef>();
    ParentThing->PTCGraphicAppearance->RegisterComponent(*(this));
}