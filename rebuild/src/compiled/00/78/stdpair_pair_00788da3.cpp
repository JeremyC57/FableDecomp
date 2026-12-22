// std::pair::pair(const CIntelligentPointer<CThing>& __a, const float& __b) -- (<CIntelligentPointer<CThing>, float>) copy both members
// Leaf: ??0?$pair@V?$CIntelligentPointer@VCThing@@@@M@std@@QAE@ABV?$CIntelligentPointer@VCThing@@@@ABM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00788DA3, 27 bytes, thiscall, `ret 8`.
// Identity (descriptive): the only caller is an unlanded make_pair 0x00788EF5 of the CTCMeleeTrap module. FableWin.pdb tc_trap.obj has
//   make_pair<CIntelligentPointer<CThing>, const float>, and ProcessPossibleStrike 0x00788700 builds pair<.., float> and converts it with 0x00788D68. The
//   bytes fit any 4-byte second member; the long instance is 0x0080DF20.
// Callees: CIntelligentPointer<CThing> copy constructor 0x004A9730.
// Shape (family M068, representative 0x004851B6): STLport `pair(const _T1& __a, const _T2& __b) : first(__a), second(__b) {}`
//   in a size-optimised module (unaligned entry, `push [esp+8]` straight from the argument slot): `optimize("s")`.
#pragma optimize("s", on)
class CThing;
class CBaseObject;
class CBaseIntelligentPointer {                           // 8 bytes: vptr, item
public:
    virtual void v00();
    CBaseObject* PItem;                                   // +0x4
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    CIntelligentPointer(const CIntelligentPointer& other);   // 0x004A9730 for CThing (RTTI vtable 0x01238C6C)
};
namespace std {
template <class _T1, class _T2> struct pair {
    pair(const _T1& __a, const _T2& __b) : first(__a), second(__b) { }
    _T1 first;
    _T2 second;
};
template struct pair<CIntelligentPointer<CThing>, float >;
}