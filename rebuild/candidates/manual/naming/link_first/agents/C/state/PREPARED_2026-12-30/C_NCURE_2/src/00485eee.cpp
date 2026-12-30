// CThing::PeekTC<const CTCFishing>(const CTCFishing**) const -- the thing's CTCFishing component (TCI_FISHING, type 0xb1): the presence bit, then the component map; false when the thing has none
// Leaf: ??$PeekTC@$$CBVCTCFishing@@@CThing@@QBE_NPAPBVCTCFishing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485EEE, 76 bytes, `ret 4`. No caller and no reference in Fable.exe.
// Identity: FableWin.pdb and Ego_d.pdb ??$PeekTC@$$CBVCTCFishing@@@CThing@@QBE_NPAPBVCTCFishing@@@Z; the body is the one of
//   the landed instances (GetTC<CTCLight> 0x00594276 and others) with type 0xb1 and the const LowerBound. Was catalogued as a made-up member GetInterface_0xb1.
// Callees: std::bitset<274>::test 0x00410DE0, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const 0x004365B0.
// Retail bytes:  push ebp ; mov ebp,esp ; push ecx ; push esi ; push edi ; mov esi,ecx ; mov edi,0xb1 ; push edi ; lea ecx,[esi+0x20] ; call bitset::test ; test al,al ; je F ; lea eax,[ebp-4] ; add esi,0x44 ; push eax ; mov ecx,esi ; mov dword ptr [ebp-4],edi ; call CVectorMap::LowerBound ; mov esi,[esi+4] ; cmp eax,esi ; je E ; cmp dword ptr [eax],edi ; jle G ; E: mov eax,esi ; G: mov eax,[eax+4] ; mov ecx,[ebp+8] ; mov [ecx],eax ; mov al,1 ; jmp R ; F: xor al,al ; R: pop edi ; pop esi ; leave ; ret 4
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CFISHINGDEF_PASS22
#define FABLE_RETAIL_CTCFISHING_PASS22
#include "engine/CVectorMap.h"      // first: the called LowerBound 0x004365B0 is compiled as its owner is (/O2), not with this file's size flags
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCFishing.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // the instance follows the mode at the end of the file: size code (`leave`)
#endif
template bool CThing::PeekTC<const CTCFishing>(const CTCFishing**) const;
