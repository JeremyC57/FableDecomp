// CThing::PeekTC<const CTCInventoryAbilities>(const CTCInventoryAbilities**) const -- the thing's CTCInventoryAbilities component (TCI_HERO_ABILITIES, type 0x6f): the presence bit, then the component map; false when the thing has none
// Leaf: ??$PeekTC@$$CBVCTCInventoryAbilities@@@CThing@@QBE_NPAPBVCTCInventoryAbilities@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00580FB8, 75 bytes, `ret 4`. No caller and no reference in Fable.exe.
// Identity: FableWin.pdb and Ego_d.pdb ??$PeekTC@$$CBVCTCInventoryAbilities@@@CThing@@QBE_NPAPBVCTCInventoryAbilities@@@Z; the body is the one of
//   the landed instances (GetTC<CTCLight> 0x00594276 and others) with type 0x6f and the const LowerBound. Was catalogued as a made-up member GetInterface_0x6f.
// Callees: std::bitset<274>::test 0x00410DE0, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const 0x004365B0.
// Retail bytes:  push ebp ; mov ebp,esp ; push ecx ; push esi ; mov esi,ecx ; push 0x6f ; lea ecx,[esi+0x20] ; call bitset::test ; test al,al ; je F ; lea eax,[ebp-4] ; add esi,0x44 ; push eax ; mov ecx,esi ; mov dword ptr [ebp-4],0x6f ; call CVectorMap::LowerBound ; mov esi,[esi+4] ; cmp eax,esi ; je E ; cmp dword ptr [eax],0x6f ; jle G ; E: mov eax,esi ; G: mov eax,[eax+4] ; mov ecx,[ebp+8] ; mov [ecx],eax ; mov al,1 ; jmp R ; F: xor al,al ; R: pop esi ; leave ; ret 4
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#include "engine/CVectorMap.h"      // first: the called LowerBound 0x004365B0 is compiled as its owner is (/O2), not with this file's size flags
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryAbilities.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // the instance follows the mode at the end of the file: size code (`leave`)
#endif
template bool CThing::PeekTC<const CTCInventoryAbilities>(const CTCInventoryAbilities**) const;
