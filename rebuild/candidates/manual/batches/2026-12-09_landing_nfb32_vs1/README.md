# Landing nfb32_vs1 (2026-12-09, account A, agent NFB32)

Three self-only rows, the no-caller virtual slots 7 / 10 / 11 of vftable 0x012B8C18:
- 0x00C55D70 `?SetDistanceExponent@CAudioContext@@UAEXJ@Z` -> `?SetHeadroom@CSalOpenAL@@UAEXH@Z` (basis `one-source:gamecoda-sdk`: SDK 2.10 COMDAT,
  40 / 40 bytes, 0 structural differences).
- 0x00C55FE0 `?SuspendContext@CAudioContext@@QAEXXZ` -> `?ProcessStart@CSalOpenAL@@UAEXXZ` and 0x00C56020 `?ProcessContext@CAudioContext@@QAEXXZ`
  -> `?ProcessEnd@CSalOpenAL@@UAEXXZ`: basis slot-position. These two are NOT the SDK instruction sequence: retail has one extra store each
  (the suspended flag +0x1B0, B's private inlines Suspend() / Resume(), which the rows call). The names rest on slots 10 / 11 of the SDK
  `??_7CSalOpenAL@@6B@` and the otherwise equal body. Accepted by the coordinator as slot-position names (as RN-NFB28-1).
- Header: engine/CSalOpenAL.h (B's), +18 lines, none removed or changed, one default-off macro `FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS`: declares
  the remaining six virtuals in SDK order and names m_fHeadroomGain +0xF8 (descriptive member name). No line B wrote is wrapped. PPID.txt.
- No table change, no tracker move. Not tested: no row emits the vftable yet; the SDK also has ProcessStart / ProcessEnd on CSalHw.
