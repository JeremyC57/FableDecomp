// Leaf: ??$fill_n@PAPAVCDrawBase@NPlayerGui@@IPAV12@@std@@YIPAPAVCDrawBase@NPlayerGui@@PAPAV12@IABQAV12@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace NPlayerGui { class CDrawBase; }

typedef NPlayerGui::CDrawBase* Draw;
template Draw* __fastcall std::fill_n(Draw*,unsigned int,Draw const&);
