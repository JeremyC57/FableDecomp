// CTCFlammable::OnSetInLimbo(bool) -- empty override: a flammable component does nothing when its thing goes into or out of limbo. Retail 0x007803F0, `ret 4`.
// Leaf: ?OnSetInLimbo@CTCFlammable@@UAEX_N@Z
// P4A_R11B5: the virtual override of CTCBase slot 16 at vftable 0x0126B1A4 (Ego_r + FableWin ?OnSetInLimbo@CTCFlammable@@UAEX_N@Z; R11b + R11c:
//   common base CTCBase slot 16 = 0x00686910, sibling anchor 0x0077CDD0 ?OnSetInLimbo@CTCHighlightItem@@UAEX_N@Z); was the stand-in
//   ?OnSetInLimbo@CTCFlammable@@QAEXH@Z. __thiscall, the argument unread.
class CTCFlammable { public: virtual void OnSetInLimbo(bool inLimbo); };
void CTCFlammable::OnSetInLimbo(bool) {}
