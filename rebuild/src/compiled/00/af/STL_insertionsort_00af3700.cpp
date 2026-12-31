// std::__insertion_sort(SNamedPairRecord* first, SNamedPairRecord* last, CKeyPairCompareLess comp) -- STLport insertion sort over 16-byte pair<CCharString, {long, long, CCharString}> records: every element after the first goes through the out-of-line __linear_insert(first, i, *i, comp)
// Leaf: ??$__insertion_sort@PAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@std@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@std@@YIXPAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@0@0V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF3700, 100 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// 4-byte comparator on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callees: 0x00AF35A0 __linear_insert(first, last, value, comp) (manifest "TreeNode_InsertSorted" is propagated; only
// this body calls it), 0x0099EC30 CCharString::CCharString(const CCharString&) (x2).
// Element: the callee orders on the CCharString at +0 (CBasicString<char>::operator< @ 0x00429950 behind the shared-block
// pointer tests), then assigns the string, two dwords and a second string at +0xC -- 16 bytes, two strings.
// Label: catalogued as `_Insertion_sort1<pair<float,CCharString>*, CKeyPairCompareLess<float,CCharString> >`
// (propagated; a pair<float, CCharString> is 8 bytes); the code is STLport's `__insertion_sort`.
// Shape: STLport's explicit pair copy constructor builds the by-value `*i` in the argument area (`sub esp,10h ; mov
// esi,esp`): the key string, then the nested second's implicit memberwise copy (two dwords and the string), its
// sources read through a second induction pointer at the inner string (`lea ebx,[edi+0Ch]`, `[ebx-8]`, `[ebx-4]`).
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/NParticleEngine_CRegisteredPSCInfo.h"

typedef std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo> TPSCPair;
typedef CKeyPairCompareLess<CCharString, NParticleEngine::CRegisteredPSCInfo> TPSCLess;
template void __fastcall std::__insertion_sort<TPSCPair*, TPSCLess>(TPSCPair*, TPSCPair*, TPSCLess);
