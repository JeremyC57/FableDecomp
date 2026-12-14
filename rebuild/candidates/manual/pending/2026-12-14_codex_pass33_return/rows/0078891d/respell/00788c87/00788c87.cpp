// Leaf: ??$fill_n@PAPAVCThingGameObject@@IPAV1@@std@@YIPAPAVCThingGameObject@@PAPAV1@IABQAV1@@Z
// Descriptive: one-source:caller. The frozen typed game-object-pointer overflow at 00788ffc calls the 23-byte fill function.
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CThingGameObject;
template CThingGameObject** FABLE_FASTCALL std::fill_n(CThingGameObject**,unsigned int,CThingGameObject* const&);
