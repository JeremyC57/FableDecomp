// CThing::PeekTC<const NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh> checks TCI_GRAPHIC_APPEARANCE_BASIC_COMPONENT and writes the component pointer on success.
// Leaf: ??$PeekTC@$$CBVCTCGraphicAppearanceAnimatedMesh@NGraphicAppearance@@@CThing@@QBE_NPAPBVCTCGraphicAppearanceAnimatedMesh@NGraphicAppearance@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad1[0x23] removed; map pointer made const (the row grades the const LowerBound).
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BB80F, oracle length 75 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebp ; mov ebp,esp ; push ecx ; push esi ; mov esi,ecx ; push 0x5c ; lea ecx,[esi+0x20] ; call bitset::test ; test al,al ; je F ; lea eax,[ebp-4] ; add esi,0x44 ; push eax ; mov ecx,esi ; mov dword ptr [ebp-4],0x5c ; call CVectorMap::LowerBound ; mov esi,[esi+4] ; cmp eax,esi ; je E ; cmp dword ptr [eax],0x5c ; jle G ; E: mov eax,esi ; G: mov eax,[eax+4] ; mov ecx,[ebp+8] ; mov [ecx],eax ; mov al,1 ; jmp R ; F: xor al,al ; R: pop esi ; leave ; ret 4
// Per-interface-type lookup on a thing's component table: the presence bitset at +0x20
// (test @ 0x00410DE0) is consulted first, then the sorted vector map at +0x44 {first, last}
// of {type, component} pairs is searched with LowerBound @ 0x004365B0 (key by address);
// a miss (end, or a larger key) yields the end entry, whose value is handed out regardless. The
// frame pointer and `leave` come from this TU's size mode, `#pragma optimize("s",on)`. The constant 0x5c is the interface type.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"

namespace NGraphicAppearance { class CTCGraphicAppearanceAnimatedMesh; }
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

template<>
inline bool CThing::PeekTC<const NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh>(const NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh** out) const
{
    if (UsingComponents.test(TCI_GRAPHIC_APPEARANCE_BASIC_COMPONENT)) {
        ETCInterfaceType type = TCI_GRAPHIC_APPEARANCE_BASIC_COMPONENT;
        const CInterfaceMap* map = &Components;   // named pointer: retail advances esi to the map once (`add esi`)
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->end() || TCI_GRAPHIC_APPEARANCE_BASIC_COMPONENT < it->first)
            it = map->end();
        *out = reinterpret_cast<const NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh*>(it->second);
        return true;
    }
    return false;
}

namespace {
// Fidelity: scaffolding, not retail. Take the address of the inline specialization
// so VC7.1 emits the same pick-any linkage as the other CThing query instances.
bool (CThing::*EmitPeekTC())(const NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh**) const
{
    return &CThing::PeekTC<const NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh>;
}
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
