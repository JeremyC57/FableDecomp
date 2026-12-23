// CCountedPointer<NPlayerGui::CDrawCombatMultiplier>::DeleteData(void*) -- the deleter of the count block: the object is destroyed (its base holds
// the vector of primitive handles at +0x1C) and freed
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawCombatMultiplier@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00443540, `__fastcall`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_HUD_COMBAT_MULTIPLIER_PASS30
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawCombatMultiplier.h"
#include "engine/CCountedPointer.h"
template void CCountedPointer<NPlayerGui::CDrawCombatMultiplier>::DeleteData(void*);
