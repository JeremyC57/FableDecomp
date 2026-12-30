// Leaf: ??0?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@QAE@ABU01@@Z
// std::pair<const EHeroAbility, SExpSpendUndo> copy constructor (caller 0x00579F5F).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00579CFB, oracle length 29 bytes.
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
struct SExpSpendUndo {
    void* m_data;
    SExpSpendUndo(const SExpSpendUndo& other);               // 0x00579C35
};
template std::pair<const EHeroAbility, SExpSpendUndo>::pair(const std::pair<const EHeroAbility, SExpSpendUndo>&);
