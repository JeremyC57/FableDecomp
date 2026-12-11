// Leaf: ??$fill_n@PAPAVCComponent@NUISystem@@IPAV12@@std@@YIPAPAVCComponent@NUISystem@@PAPAV12@IABQAV12@@Z
// The component-pointer vector at 00485DBC fills the newly allocated entries.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"

namespace NUISystem { class CComponent; }
template NUISystem::CComponent** FABLE_FASTCALL std::fill_n(NUISystem::CComponent**, unsigned int, NUISystem::CComponent* const&);
