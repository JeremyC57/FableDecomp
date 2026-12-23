// CTCLight::ApplyDefActiveState() -- once a light def is attached and the component is not yet initialised, switch the light on or off from the def's default-active byte (+0x40) through SetActive
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00641480, length 25 bytes.
// Leaf: ?OnInitialActivate@CTCLight@@UAEXXZ
// Callees: CTCLight::SetActive(bool) @ 0x006412B0 (the byte widened with `movzx` and pushed).
// Vtable: slot 6 of CTCLight's primary vtable (0x0125A194); the slot's real name is not recorded (catalog "vfunc_6"),
// so the method is named from what it does. Layout (local model, no engine header): PLightDef +0x18 (the def pointer),
// Initialised +0x28 (PDB offsets; nothing before the first retail vector moves).
// Shape: two early-outs then the call; retail keeps `call ; ret` for the last call.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT
#include "engine/CTCBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CTCGraphicAppearance; }
class CLightDef { public:
    unsigned char _pad_0x00[0x40];
    bool          m_bStartActive;                  // +0x40
};

class CTCLight : public CTCBase, public NGraphicAppearance::CAGraphicAppearanceComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCLight();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
 public:
    unsigned char    _pad_0x00[8];
    const CLightDef* PLightDef;                    // +0x18
    unsigned char    _pad_0x1c[0x28 - 0x1c];
    bool             Initialised;                  // +0x28
    void SetActive(bool active);                   // 0x006412B0
    
};
void CTCLight::OnInitialActivate()
{
    if (PLightDef && !Initialised)
        SetActive(PLightDef->m_bStartActive);
}
