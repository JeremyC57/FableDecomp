// Leaf: ??$fill_n@PAPAVCComponent@NUISystem@@IPAV12@@std@@YIPAPAVCComponent@NUISystem@@PAPAV12@IABQAV12@@Z
// Flags: /Gr
#pragma optimize("s",on)
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace NUISystem { class CComponent; }
template NUISystem::CComponent** FABLE_FASTCALL std::fill_n(NUISystem::CComponent**,unsigned int,NUISystem::CComponent* const&);
