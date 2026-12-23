// NUISystem::CScrollingViewport::CScrollingViewport(long def) -- the CViewport base (0x0054EA00 with the def), the three vtables of this class (0x012468D4 at +0, 0x012468AC at +4, 0x012468A4 at +0x18: the primary and two secondary bases), the dwords +0x188 / +0x18c / +0x194 / +0x198 cleared and the byte +0x190 set, then GetDataFromDef (0x0053ED40)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0053F120, length 79 bytes.
// Callees: CViewport::CViewport @ 0x0054EA00, CScrollingViewport::GetDataFromDef @ 0x0053ED40. Vtables from rtti-vtables.tsv. Shape: `this` in esi, one zero register, `ret 4`.
#define FABLE_RETAIL_CVIEWPORT
#include "engine/NUISystem_CViewport.h"
namespace NUISystem { enum EEvent; }
namespace NUISystem {
}

namespace NUISystem {
class CScrollingViewport : public CViewport {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CScrollingViewport();
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void ChangeState(unsigned long);
    virtual void ScrollChildren(bool);
    virtual void Update(float);
    virtual float GetScrollingSpeed();
 public:           // vtables 0x012468D4 / 0x012468AC / 0x012468A4
    unsigned char _tail_of_base[20];                      // the shared base class is 20 bytes shorter than retail's
    long m_188;                                    // +0x188
    long m_18c;                                    // +0x18c
    bool m_190;                                    // +0x190
    long m_194;                                    // +0x194
    long m_198;                                    // +0x198
    CScrollingViewport(long def);
    void GetDataFromDef();                         // 0x0053ED40
};
}

NUISystem::CScrollingViewport::CScrollingViewport(long def)
    : CViewport(def), m_188(0), m_18c(0), m_190(true), m_194(0), m_198(0)
{
    GetDataFromDef();
}