// std::_Construct of CCountedPointer<NCreatureAction::CActionEventBase> (STLport: placement new of a copy).
// Leaf: ??$_Construct@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@V1@@std@@YIXPAV?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@ABV1@@Z
// Naming (R1, 2026-12-24): the self was ??$_Construct@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@V1@@std@@YIXPAV?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@ABV1@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062EE60.
#include <new>
namespace NCreatureAction { class CActionEventBase; }
#include "engine/CCountedPointer.h"
namespace std {
template <class _T1, class _T2>
void __fastcall _Construct(_T1* __p, const _T2& __val)
{
    new (__p) _T1(__val);
}
template void __fastcall _Construct(CCountedPointer<NCreatureAction::CActionEventBase>*, const CCountedPointer<NCreatureAction::CActionEventBase>&);
}
