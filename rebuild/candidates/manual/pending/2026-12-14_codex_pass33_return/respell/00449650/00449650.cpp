// Leaf: ?Update@?$CVectorMap@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CCountedPointer.h"
#include "engine/EGameAction.h"
#include "engine/CVectorMap.h"
class CInputTypeBase;
typedef CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase> > ControlMap;

template void ControlMap::Update();
