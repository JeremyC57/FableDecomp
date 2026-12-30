// CVectorMap<long, EHeroAbility>::Insert(const long& key, const EHeroAbility& value) -- append a {key, value} pair to the map's vector and mark the map dirty
// Leaf: ?Insert@?$CVectorMap@JW4EHeroAbility@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@@QAEXABJABW4EHeroAbility@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9E36, 42 bytes, `ret 8`; ebp frame of a size TU with frame pointers kept
//   (`#pragma optimize("y", off)` + `("s", on)`: `push ebp ; mov ebp,esp ; push ecx ; push ecx` ... `leave`).
// Name: in FableWin.pdb and Ego_d.pdb; Ego_r.pdb has LowerBound and Sort of the same map.
// Callee: std::vector<std::pair<long, EHeroAbility> >::push_back(const pair&) 0x005F9C4F (landed), which gives the key and value types
//   (CTCInventoryAbilities::AbilityButtons is a CVectorMap<long, EHeroAbility>).
// Layout: PDB CVectorMap = vector (12 bytes) + empty CKeyPairCompareLess (+0xC) + Dirty (+0xD), as the landed 0x006FCF40 / 0x00AF2910 family.
// Shape: the pair temporary is built in the 8-byte frame (key at [ebp-8], value at [ebp-4]) by the inline pair constructor,
//   its address is pushed before `this` moves to esi; the Dirty store follows the call.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE     // push_back declared only
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/EHeroAbility.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void CVectorMap<long, EHeroAbility>::Insert(const long&, const EHeroAbility&);
