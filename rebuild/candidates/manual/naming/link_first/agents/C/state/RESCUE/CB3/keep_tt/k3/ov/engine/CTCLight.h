#ifndef FABLE_ENGINE_CTCLIGHT_H
#define FABLE_ENGINE_CTCLIGHT_H
#include "engine/CTCBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CLightDef.h"
#include "stlport/fable_containers.h"
class CGuiVarTransferStruct;
namespace NGraphicAppearance {class CPrimitive;}
// Layout: complete both-PDB CTCLight; two native STLport vectors give size68.
#ifdef FABLE_RETAIL_VT_CTCLIGHT
class CCharString; class CPersistContext; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CTCGraphicAppearance; }
#endif
class CTCLight:public CTCBase,public NGraphicAppearance::CAGraphicAppearanceComponent {
#ifdef FABLE_RETAIL_VT_CTCLIGHT
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCLight();
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
#endif
public:
#ifdef FABLE_RETAIL_CTCLIGHT_ACTIVE_PASS27
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_LIGHT; }
#else
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType();
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual ETCInterfaceType GetInterfaceType() const;
#endif
public:
 static CTCBase * FABLE_FASTCALL Alloc(CThing & p0);
public:
 static CCharString FABLE_FASTCALL StatGetClassTypeName();
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual CCharString GetClassTypeName() const;
#endif
public:
 CTCLight(const CTCLight & p0);
public:
 CTCLight(CThing & p0);
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual ~CTCLight();
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual void OnAppearanceClear();
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance & p0,const NGraphicAppearance::CGraphicAppearanceDrawInfo & p1);
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual void FrameUpdate();
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual bool HasFrameUpdate() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual void OnInitialActivate();
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual bool IsComponentSerialisable() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual void OnSerialise(CPersistContext & p0,bool p1);
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual void GetPropertiesStruct(CGuiVarTransferStruct & p0) const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCLIGHT
 virtual void SetFromPropertiesStruct(const CGuiVarTransferStruct & p0);
#endif
public:
#ifdef FABLE_RETAIL_CTCLIGHT_ACTIVE_PASS27
 bool IsActive() const { return Active; }
#else
 bool IsActive() const;
#endif
public:
 void SetActive(bool p0);
public:
 bool IsOverridden() const;
public:
 void SetOverridden(bool p0);
public:
 void SetColour(const CRGBColour & p0);
public:
 void SetInnerRadius(float p0);
public:
 void SetOuterRadius(float p0);
public:
 void SetFlicker(float p0);
public:
 void SetInverted(bool p0);
public:
 void SetLightDef(const CDefPointer<CLightDef const > & p0);
protected:
 void DrawLight(long p0,const C3DVector & p1,NGraphicAppearance::CTCGraphicAppearance & p2,const NGraphicAppearance::CGraphicAppearanceDrawInfo & p3);
protected:
 void DrawFlare(long p0,const C3DVector & p1,NGraphicAppearance::CTCGraphicAppearance & p2,const NGraphicAppearance::CGraphicAppearanceDrawInfo & p3);
protected:
#ifdef FABLE_RETAIL_CTCLIGHT_DRAWLIGHT
 const CRGBColour & GetColour() const{if(Overridden)return PLightInfo->Colour;return PLightDef->Colour;}
#else
 const CRGBColour & GetColour() const;
#endif
protected:
 long GetHaloGraphic() const{if(Overridden)return 0;return PLightDef->HaloGraphic;}
protected:
#ifdef FABLE_RETAIL_CTCLIGHT_DRAWLIGHT
 float GetInnerRadius() const{if(Overridden)return PLightInfo->InnerRadius;return PLightDef->InnerRadius;}
#else
 float GetInnerRadius() const;
#endif
protected:
#ifdef FABLE_RETAIL_CTCLIGHT_DRAWLIGHT
 float GetOuterRadius() const{if(Overridden)return PLightInfo->OuterRadius;return PLightDef->OuterRadius;}
#else
 float GetOuterRadius() const;
#endif
protected:
 float GetFlicker() const;
protected:
 float GetFlickerSpeed() const;
protected:
#ifdef FABLE_RETAIL_CTCLIGHT_DRAWLIGHT
 bool IsInverted() const{if(Overridden)return PLightInfo->Inverted;return PLightDef->Inverted;}
#else
 bool IsInverted() const;
#endif
protected:
 void AttachParticles();
public:
 CTCLight & operator=(const CTCLight & p0);
protected:
#ifdef FABLE_RETAIL_CTCLIGHT_DRAWLIGHT
 // Opt-in (chunk 2020, row 0x006414A0 DrawLight): the nested CTCLight::CLightInfo (Ego_r.pdb, 0x18 bytes; FableWin ??0CLightInfo@CTCLight@@QAE@XZ)
 // with its members at the offsets DrawLight and the landed setters read (Colour +0, InnerRadius +4, OuterRadius +8, Flicker +0xC,
 // LightingChannelsEffected +0x10, Inverted +0x14), and the protected getters' bodies above: FableWin.pdb ?GetColour@CTCLight@@IBEABVCRGBColour@@XZ,
 // ?GetInnerRadius@CTCLight@@IBEMXZ, ?GetOuterRadius@CTCLight@@IBEMXZ, ?IsInverted@CTCLight@@IBE_NXZ -- inline in retail (no out-of-line copy
 // bound; DrawLight expands each as `Overridden ? PLightInfo->X : PLightDef->X`, 0x0064151E / 0x00641986 / 0x0064199F / 0x0064191E).
 class CLightInfo {
 public:
  CRGBColour Colour;
  float InnerRadius;
  float OuterRadius;
  float Flicker;
  unsigned long LightingChannelsEffected;
  bool Inverted;
 };
#else
 class CLightInfo;
#endif
 CCountedPointer<CLightInfo> PLightInfo;
 CDefPointer<const CLightDef> PLightDef;
 bool Active,Overridden;
 float AccumilativeFlickerFactor,OldAccumilativeFlickerFactor;
 bool Initialised;
private:
 std::vector<NGraphicAppearance::CPrimitive*> FlareSprites,Lights;
};
FABLE_STATIC_ASSERT_AT(132, sizeof(CTCLight)==68);
#endif
