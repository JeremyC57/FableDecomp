// NPlayerGui::CDrawBase::GetPlayer, mutable overload, retail 0x00643D7C
// Leaf: ?GetPlayer@CDrawBase@NPlayerGui@@QAEAAVCPlayer@@XZ
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#include "engine/NPlayerGui_CDrawBase.h"

namespace {
// Taking its address emits the original shared inline member in this owning translation unit.
typedef CPlayer& (NPlayerGui::CDrawBase::*PlayerGetter)();
template<PlayerGetter Getter> PlayerGetter ReferencePlayerGetter() {
    return Getter;
}
template PlayerGetter ReferencePlayerGetter<&NPlayerGui::CDrawBase::GetPlayer>();
}
