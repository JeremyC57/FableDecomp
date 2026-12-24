// NUISystem::CText::MakeUnavailable() -- the text is not available any more
// Leaf: ?MakeUnavailable@CText@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054FF70, 8 bytes, thiscall; slot 92 of the class table 0x01249CCC.
// Name: FableWin.pdb; Ego_r.pdb has the class and the function too, its body folded with an equal one. Member name Unavailable: Ego_r.pdb.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
class C2DBoxF; class C2DVector; class CCharString; template <class T> class CCountedPointer; class CEnginePrimitiveHandle; class CFontBank; class CIEngine; class CWideString;
namespace NUISystem { class CComponent; enum ETextAlignement; }
namespace NUISystem {
class CText : public NUISystem::CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CText();
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
    virtual const CWideString &GetValue();
    virtual void SetValue(const CCharString &, bool, bool);
    virtual void SetValue(const CWideString &, bool, bool);
    virtual void SetValue(unsigned long, const CWideString &, bool);
    virtual void Initialise();
    virtual float CanScroll(bool, C2DBoxF &);
    virtual CCountedPointer< ::CFontBank> &GetFont();
    virtual C2DVector GetSize() const;
    virtual C2DVector GetDynamicSize() const;
    virtual void MakeUnavailable();
    virtual void MakeUnavailableDynamically();
    virtual void MakeAvailable();
    virtual void MakeAvailableDynamically();
    virtual void SetTextWindow(C2DBoxF &);
    virtual C2DBoxF &GetTextWindow();
    virtual void ForceWidth(float);
    virtual void Update(float);
    virtual NUISystem::ETextAlignement GetAlignment() const;

private:
    unsigned char _pad[0x2d];
    bool Unavailable;                      // +0x189
};

void CText::MakeUnavailable()
{
    Unavailable = true;
}

}
