# B_ANIMFILTER_2: 51 rows emit CAnimFilterBase's deleting destructor with its retail bytes

Base: __BASE__. Gate: __GATED__

**What it does.** Each of these rows has its own pick-any copy of `??_GCAnimFilterBase@@UAEPAXI@Z`. Its home is 0x0041CCE4, slot 2 of the vftable 0x0122FFCC: 29 bytes of size code. The copies here had 31 bytes (speed mode). The class is now compiled in size mode, so every copy is IDENTICAL (comdat_cmp) to the home. No function of a row changes.

**Why now.** B_STRONG_30 gave 0x0041CCE4 its self_symbols line and corrected the wrong name of 0x00834CD0. Since then these copies read NEQ against the right home. They are the outside copies which that kit lists under the Differing-definer rule.

**How.** One line per file, `#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27`, the switch engine/CAnimFilterBase.h already has. No header edit.

**Edited (44).** 0x00740B60 0x00740C30 0x00740D00 0x00740EA0 0x00740F70 0x00741040 0x007411E0 0x00741390 0x007413C0 0x00741590 0x00741730 0x00741800 0x00741C40 0x00743600 0x00743FE0 0x00744040 0x00744160 0x00747330 0x00754050 0x0077D230 0x007F8C20 0x007F8F30 0x00830F20 0x00835E30 0x00847DF0 0x00863110 0x008664F0 0x0087F3A0 0x008A8C60 0x008AC3F0 0x008AC4D0 0x008CC0B0 0x008CC180 0x008CC310 0x008CC330 0x008D7E60 0x008E31A0 0x008E3A20 0x008EAC40 0x0090D030 0x0092D7C0 0x0092DA20 0x00938380 0x00981410

**Thin rows that follow their parent, no edit (7).** 0x00741370 (of 0x00741390), 0x00743D40 (of 0x00744040), 0x00744130 (of 0x00744040), 0x007441A0 (of 0x00744160), 0x008AC4B0 (of 0x008AC3F0), 0x008E3700 (of 0x008D7E60), 0x008EC050 (of 0x008EAC40)

**Tests.** Unchanged; every row's test was run (`logs/kit_tests.log`).

**Left.** Nothing in the listed rows. Two differing copies of 30 bytes, 0x0073E0D0 and 0x008E72D0, stay until B_ANIMFILTER_4.

**Queue subject.** 51 rows emit CAnimFilterBase's deleting destructor with its retail bytes, 0 tracker moves (B_ANIMFILTER_2)
