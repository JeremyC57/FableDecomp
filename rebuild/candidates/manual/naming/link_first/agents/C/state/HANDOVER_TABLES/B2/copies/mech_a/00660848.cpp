// CThing::PeekTC<const CTCCrateStack> checks TCI_CRATE_STACK and writes the component pointer on success.
// Leaf: ??$PeekTC@$$CBVCTCCrateStack@@@CThing@@QBE_NPAPBVCTCCrateStack@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad1[0x23] removed; map pointer made const (the row grades the const LowerBound).
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00660848, oracle length 76 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebp ; mov ebp,esp ; push ecx ; push esi ; mov esi,ecx ; push 0xb5 ; lea ecx,[esi+0x20] ; call bitset::test ; test al,al ; je F ; lea eax,[ebp-4] ; add esi,0x44 ; push eax ; mov ecx,esi ; mov dword ptr [ebp-4],0xb5 ; call CVectorMap::LowerBound ; mov esi,[esi+4] ; cmp eax,esi ; je E ; cmp dword ptr [eax],0xb5 ; jle G ; E: mov eax,esi ; G: mov eax,[eax+4] ; mov ecx,[ebp+8] ; mov [ecx],eax ; mov al,1 ; jmp R ; F: xor al,al ; R: pop esi ; leave ; ret 4
// Per-interface-type lookup on a thing's component table: the presence bitset at +0x20
// (test @ 0x00410DE0) is consulted first, then the sorted vector map at +0x44 {first, last}
// of {type, component} pairs is searched with LowerBound @ 0x004365B0 (key by address);
// a miss (end, or a larger key) yields the end entry, whose value is handed out regardless. The
// frame pointer and `leave` come from this TU's settings: `#pragma optimize("y",off)` +
// `("s",on)`. The constant 0xb5 is the interface type. One of 25 bodies.
// Selection fix (kit LF2_CRATE_1, rule "A caller copy identical to a NODUPLICATES home", the 0x008C3510 form): the explicit
//   specialization is `inline`, and an address-taking scaffolding helper emits its pick-any COMDAT. Retail has no call or address
//   reference to 0x00660848 in .text (rel32 and absolute scan): it is an unreferenced pick-any copy a caller unit emitted. The
//   ported 0x00659C7E unit emits a comdat_cmp IDENTICAL copy.
#pragma optimize("s", on)

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"

class CTCCrateStack;
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

template<> inline
bool CThing::PeekTC<const CTCCrateStack>(const CTCCrateStack** out) const
{
    if (UsingComponents.test(TCI_CRATE_STACK)) {
        ETCInterfaceType type = TCI_CRATE_STACK;
        const CInterfaceMap* map = &Components;   // named pointer: retail advances esi to the map once (`add esi`)
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->end() || TCI_CRATE_STACK < it->first)
            it = map->end();
        *out = reinterpret_cast<const CTCCrateStack*>(it->second);
        return true;
    }
    return false;
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline specialization's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef bool (CThing::*PeekTCConstCTCCrateStackPtr)(const CTCCrateStack**) const;
PeekTCConstCTCCrateStackPtr AddressOfPeekTCConstCTCCrateStack() { return &CThing::PeekTC<const CTCCrateStack>; }
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
