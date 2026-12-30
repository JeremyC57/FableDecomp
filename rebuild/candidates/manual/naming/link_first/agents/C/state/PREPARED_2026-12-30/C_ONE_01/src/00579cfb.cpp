// Leaf: ??0?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@QAE@ABU01@@Z
// std::pair<const EHeroAbility, SExpSpendUndo> copy constructor (caller 0x00579F5F).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00579CFB, oracle length 29 bytes.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
struct SExpSpendUndo {
    void* m_data;
    SExpSpendUndo(const SExpSpendUndo& other);               // 0x00579C35
};
#include "engine/EHeroAbility.h"
namespace std {
template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair(const pair& other) : first(other.first), second(other.second) { }
};
}
template struct std::pair<const EHeroAbility, SExpSpendUndo>;
