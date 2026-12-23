// Leaf: ?MakeUnavailableDynamically@CText@NUISystem@@UAEXXZ
// CText::vfunc_93() -- sets the byte flag at +0x189
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054FF80, oracle length 8 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov byte ptr [ecx+0x189],1 ; ret
// Virtual setter: writes 1 into the one-byte member at +0x189 and returns. The class comes
// from the vtable-slot label of this address; the flag's name is descriptive. One of 9 bodies.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
class C2DBoxF; class C2DVector; class CCharString; template <class T> class CCountedPointer; class CEnginePrimitiveHandle; class CFontBank; class CIEngine; class CWideString;
namespace NUISystem { class CComponent; enum ETextAlignement; }
namespace NUISystem { 
struct CText : public NUISystem::CChangingStateComponent {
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

    
    unsigned char _pad[0x2d];
    bool m_flag;                           // +0x189
};
}namespace NUISystem {

void CText::MakeUnavailableDynamically()
{
    m_flag = true;
}

}