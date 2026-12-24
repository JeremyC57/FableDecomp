// NUISystem::CIconText::MakeUnavailableDynamically() -- the text is not available any more
// Leaf: ?MakeUnavailableDynamically@CIconText@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00543A90, 8 bytes, thiscall; slot 93 of the class table 0x012470CC.
// Name: Ego_r.pdb and FableWin.pdb. Member name Unavailable: Ego_r.pdb.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
class C2DBoxF; class C2DVector; class CCharString; template <class T> class CCountedPointer; class CEnginePrimitiveHandle; class CFontBank; class CIEngine; class CWideString;
namespace NUISystem { class CComponent; enum EIconFlags; enum ETextAlignement; }
namespace NUISystem {
class CIconText : public NUISystem::CChangingStateComponent {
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

private:
    unsigned char _pad[0x10];
    bool Unavailable;                      // +0x16c
};

void CIconText::MakeUnavailableDynamically()
{
    Unavailable = true;
}

}
