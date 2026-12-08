// CIntelligentPointer<CThingCreatureBase>::operator=(const CIntelligentPointer<CThingCreatureBase>&) -- smart-pointer copy assignment:
// SetPItem(other.GetPItem()); return *this;
// Leaf: ??4?$CIntelligentPointer@VCThingCreatureBase@@@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00668B80, 26 bytes, thiscall, `ret 4`: GetPItem 0x00A01B50 on the source, SetPItem 0x00A01B90.
// Name: Ego_r.pdb + FableWin.pdb ??4?$CIntelligentPointer@VCThingCreatureBase@@@@QAEAAV0@ABV0@@Z; reloc_bindings binds it here
//   (witness 0x0094F480). Respelt (account B name fix acctB_b12b, B12B 0x0078FD60's pick-any copy is byte-EQ here) from the made-up
//   non-template `??4CIntelligentPointer@@QAEAAV0@AAV0@@Z` onto the shared engine/CIntelligentPointer.h (its ASSIGN_OUTOFLINE
//   declaration; the body is the ASSIGN branch's, as the landed instances 0x004A9760 / 0x0048BD20 / 0x0050F440).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;
template<class T> CIntelligentPointer<T>& CIntelligentPointer<T>::operator=(const CIntelligentPointer& other)
{
    SetPItem(other.GetPItem());
    return *this;
}
template CIntelligentPointer<CThingCreatureBase>& CIntelligentPointer<CThingCreatureBase>::operator=(const CIntelligentPointer<CThingCreatureBase>&);
