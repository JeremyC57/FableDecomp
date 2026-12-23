# B_ANIMFILTER_3: 22 rows emit CAnimFilterBase's deleting destructor with its retail bytes

Base: __BASE__. Gate: __GATED__

**What it does.** Each of these rows has its own pick-any copy of `??_GCAnimFilterBase@@UAEPAXI@Z`. Its home is 0x0041CCE4, slot 2 of the vftable 0x0122FFCC: 29 bytes of size code. The copies here had 31 or 32 bytes. The class is now compiled in size mode, so every copy is IDENTICAL (comdat_cmp) to the home. No function of a row changes.

**Why now.** B_STRONG_30 gave 0x0041CCE4 its self_symbols line and corrected the wrong name of 0x00834CD0. Since then these copies read NEQ against the right home. They are the outside copies which that kit lists under the Differing-definer rule.

**How.** No header edit.

| Rows | Change |
|---|---|
| 0x0073EA40 0x00742CE0 0x00742DA0 0x00742E60 0x00743120 0x00743530 0x007436D0 0x00861E60 0x008E37C0 | the local CAnimFilterBase is replaced by engine/CAnimFilterBase.h |
| 0x0078809B 0x00788406 0x007884F5 | the switch and the header stand above the "y" / "s" pragmas (Include-order note in the row) |
| 0x00740540 0x00752640 0x008619C0 0x008C36D0 0x008DB030 0x008DB0E0 0x008DB190 0x008E7040 0x0093B1D0 0x00970610 | optimize("s", on) / optimize("", on) around the existing local class |

- Why the pragma pair in ten rows: the local derived filter there does not declare the two pure virtuals of the header's base, so with the header it does not compile unless that local model is widened. The pair changes no model.
- **Not in the kit: 0x0073E0D0 and 0x008E72D0** (30 bytes at HEAD: the local base only declares its destructor). With the header alone, `??_GCAnimFilterOf3Groups` and `??_GCModeDragonBase` in them change but still differ from their homes 0x0073E190 and 0x00741D60. Both rows need more classes ported: B_ANIMFILTER_4.

**Tests.** Unchanged; every row's test was run (`logs/kit_tests.log`).

**Left.** Nothing in the listed rows. Two differing copies of 30 bytes, 0x0073E0D0 and 0x008E72D0, stay until B_ANIMFILTER_4.

**Queue subject.** 22 rows emit CAnimFilterBase's deleting destructor with its retail bytes, 0 tracker moves (B_ANIMFILTER_3)
