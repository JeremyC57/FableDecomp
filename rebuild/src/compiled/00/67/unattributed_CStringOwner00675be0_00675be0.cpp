// CStringOwner_00675be0::CStringOwner_00675be0() -- constructs one CRandomAppearanceMorph member at +0x0; the owning class is not identified
// Leaf: ??0CStringOwner_00675be0@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00675BE0, length 12 bytes.
// Callees: CRandomAppearanceMorph::CRandomAppearanceMorph @ 0x0086C4D0.
// No class table is stored and nothing else is initialised, so the bytes do not name the owner.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_CTOR_ONE
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL
#include "engine/CRandomAppearanceMorph.h"

struct CStringOwner_00675be0 {
    CRandomAppearanceMorph m_morph;                  // +0x0

    CStringOwner_00675be0();
};

CStringOwner_00675be0::CStringOwner_00675be0()
    : m_morph()
{
}
