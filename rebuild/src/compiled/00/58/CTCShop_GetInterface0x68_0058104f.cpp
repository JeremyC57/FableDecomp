// CThing::PeekTC<const CTCHeroExperience>(const CTCHeroExperience**) const -- the thing's CTCHeroExperience component (TCI_HERO_EXPERIENCE, type 0x68): the presence bit, then the component map; false when the thing has none
// Leaf: ??$PeekTC@$$CBVCTCHeroExperience@@@CThing@@QBE_NPAPBVCTCHeroExperience@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0058104F, 75 bytes, `ret 4`. No caller and no reference in Fable.exe.
// Identity: FableWin.pdb and Ego_d.pdb ??$PeekTC@$$CBVCTCHeroExperience@@@CThing@@QBE_NPAPBVCTCHeroExperience@@@Z; the body is the one of
//   the landed instances (GetTC<CTCLight> 0x00594276 and others) with type 0x68 and the const LowerBound. Was catalogued as a made-up member GetInterface_0x68.
// Callees: std::bitset<274>::test 0x00410DE0, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const 0x004365B0.
// Retail bytes:  push ebp ; mov ebp,esp ; push ecx ; push esi ; mov esi,ecx ; push 0x68 ; lea ecx,[esi+0x20] ; call bitset::test ; test al,al ; je F ; lea eax,[ebp-4] ; add esi,0x44 ; push eax ; mov ecx,esi ; mov dword ptr [ebp-4],0x68 ; call CVectorMap::LowerBound ; mov esi,[esi+4] ; cmp eax,esi ; je E ; cmp dword ptr [eax],0x68 ; jle G ; E: mov eax,esi ; G: mov eax,[eax+4] ; mov ecx,[ebp+8] ; mov [ecx],eax ; mov al,1 ; jmp R ; F: xor al,al ; R: pop esi ; leave ; ret 4
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#include "engine/CVectorMap.h"      // first: the called LowerBound 0x004365B0 is compiled as its owner is (/O2), not with this file's size flags
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCHeroExperience.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // the instance follows the mode at the end of the file: size code (`leave`)
#endif
template bool CThing::PeekTC<const CTCHeroExperience>(const CTCHeroExperience**) const;
