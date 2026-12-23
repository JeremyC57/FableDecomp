# B_ANIMFILTER_1: 51 rows emit CAnimFilterBase's deleting destructor with its retail bytes

Base: __BASE__. Gate: __GATED__

**What it does.** Each of these rows has its own pick-any copy of `??_GCAnimFilterBase@@UAEPAXI@Z`. Its home is 0x0041CCE4, slot 2 of the vftable 0x0122FFCC: 29 bytes of size code. The copies here had 31 bytes (speed mode). The class is now compiled in size mode, so every copy is IDENTICAL (comdat_cmp) to the home. No function of a row changes.

**Why now.** B_STRONG_30 gave 0x0041CCE4 its self_symbols line and corrected the wrong name of 0x00834CD0. Since then these copies read NEQ against the right home. They are the outside copies which that kit lists under the Differing-definer rule.

**How.** One line per file, `#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27`, the switch engine/CAnimFilterBase.h already has. No header edit.

**Edited (49).** 0x005CDA50 0x005E5F30 0x00607330 0x006096E0 0x0064E978 0x00662A00 0x00662B10 0x00662C10 0x00662CC0 0x00662D80 0x00662EF0 0x00662FA0 0x006631C0 0x006632A0 0x00663610 0x006668A0 0x00670D50 0x00680050 0x0070B4D0 0x007310C0 0x00732850 0x00739DB0 0x00739E20 0x0073E970 0x0073EC70 0x0073ED50 0x0073EE30 0x0073EF00 0x0073EFD0 0x0073F0A0 0x0073F240 0x0073F3E0 0x0073F4B0 0x0073F580 0x0073F650 0x0073F7F0 0x0073F8C0 0x0073F990 0x0073FB30 0x0073FC10 0x0073FCE0 0x0073FF70 0x00740040 0x00740420 0x00740570 0x00740640 0x00740750 0x007408F0 0x00740A90

**Thin rows that follow their parent, no edit (2).** 0x0073FCB0 (of 0x0073FC10), 0x0073FD80 (of 0x0073FCE0)

**Tests.** Unchanged; every row's test was run (`logs/kit_tests.log`).

**Left.** Nothing in the listed rows. Two differing copies of 30 bytes, 0x0073E0D0 and 0x008E72D0, stay until B_ANIMFILTER_4.

**Queue subject.** 51 rows emit CAnimFilterBase's deleting destructor with its retail bytes, 0 tracker moves (B_ANIMFILTER_1)
