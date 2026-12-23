// CIconText::CIconText(long) -- initialize UI text, font pointer, primitive handles and icon vectors
// Retail00542330,178 bytes. Actual fable_string.h CWideString and actual donor UI base headers retained.
// Actual global CComponent/CObserver donor views are348/24 bytes; native projections below
// are308/20 bytes because of retail container layouts (RTTI base offsets0/4/18).
// CIconText,CChangingStateComponent,CUIInterface,CActionParam,CBaseClass and handle headers do not exist.
// RTTI12470CC confirms actual bases CChangingStateComponent/CComponent/CUIInterface+0/CObserver+4/CActionParam+18.
// 0052CC50 is CChangingStateComponent ctor (manifest propagated CDraggableInto is wrong).
// Native UI containers shrink CComponent348 donor ->308 retail and changing396 ->348.
// Genuine virtual destructors in all3 bases create native vptr stores, no fake slots.
// CWideString ctor0099AED0; CBaseClass ctor0099A2D0; GetDataFromDef00541FD0.
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "fable_string.h"
#include "engine/_quarantine/CComponent.h"
#include "engine/CObserver.h"
#include "engine/NUISystem_CChangingStateComponent.h"
class C2DBoxF; class C2DVector; class CCharString; template <class T> class CCountedPointer; class CEnginePrimitiveHandle; class CFontBank; class CIEngine; class CWideString;
namespace NUISystem { class CComponent; enum EIconFlags; enum ETextAlignement; }
typedef ::CComponent CComponentDonorLayout;
typedef ::CObserver CObserverDonorLayout;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CEnginePersistentPrimitiveBase;
class CEnginePrimitiveHandle : public CBaseClass { public:
 CEnginePersistentPrimitiveBase* Data;
 CEnginePrimitiveHandle() : Data(0) {} //own VT0122F598, genuine inline default ctor
 virtual ~CEnginePrimitiveHandle();
};
template<class T> struct CNativeVector {
 T *First,*Last,*End;
 CNativeVector() : First(0),Last(0),End(0) {}
};
namespace NUISystem {
class CFontBank;
struct CFontPointer { CFontBank* Data;void* Info;CFontPointer():Data(0),Info(0) {} };
class CIconText : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CIconText();
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
    virtual void Update(float);
    virtual void Initialise();
    virtual C2DVector GetSize() const;
    virtual C2DVector GetDynamicSize() const;
    virtual float CanScroll(bool, C2DBoxF &);
    virtual void MakeUnavailable();
    virtual void MakeUnavailableDynamically();
    virtual void MakeAvailable();
    virtual void MakeAvailableDynamically();
    virtual void ChangeState(unsigned long);
    virtual const CWideString &GetValue();
    virtual void SetValue(const CCharString &);
    virtual void SetValue(const CWideString &);
    virtual void SetValue(unsigned long);
    virtual CCountedPointer< ::CFontBank> &GetFont();
    virtual void SetTextWindow(C2DBoxF &);
    virtual void ClearIcons();
    virtual void AddIcon(long, long, NUISystem::EIconFlags);
    virtual void InitIcons();
    virtual NUISystem::ETextAlignement GetAlignment() const;
 public:
 CWideString Text,DisplayText;
 CFontPointer PFont;
 bool Unavailable;
 CEnginePrimitiveHandle TextHandle,DropShadowHandle;
 CNativeVector<CEnginePrimitiveHandle> IconHandles;
 struct CEmbeddedIcon;
 CNativeVector<CEmbeddedIcon> Icons;
 float Window[4],PositionOffset[2];
 fable_u8 NoRenderNextFrame;
 CIconText(long);
 void GetDataFromDef(); //00541FD0 ?GetDataFromDef@CIconText@NUISystem@@QAEXXZ (Ego_r.pdb 0x005BB900 / FableWin.pdb 0x02262EA0; NF28: was UpdateFont)
};
FABLE_STATIC_ASSERT(sizeof(CChangingStateComponent)==0x15c);
CIconText::CIconText(long parent) : CChangingStateComponent(parent) {
 NoRenderNextFrame=0;
 GetDataFromDef();
 Unavailable=false;
}
}