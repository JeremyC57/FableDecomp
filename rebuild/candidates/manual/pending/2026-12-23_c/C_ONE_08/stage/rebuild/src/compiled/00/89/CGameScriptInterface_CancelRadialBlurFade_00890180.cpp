// Leaf: ?CancelRadialBlurFade@CGameScriptInterface@@UBEXXZ
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"  // retyped onto the PDB layout; byte parity re-verified

#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_CANCELRADIALBLURFADE_ONE
#include "engine/CEnvironmentSpellEffectInterpolator.h"

struct CInner {
    char pad[0x1964];
    CEnvironmentSpellEffectInterpolator* fld;
};
class CWorld { public:
    char pad[0x18];
    CInner* inner;
};

void CGameScriptInterface::CancelRadialBlurFade() const
{
    CGameScriptInterface* self = const_cast<CGameScriptInterface*>(this);
    self->World->inner->fld->CancelRadialBlurFade();
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_CancelRadialBlurFade -> CGameScriptInterface::CancelRadialBlurFade, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
