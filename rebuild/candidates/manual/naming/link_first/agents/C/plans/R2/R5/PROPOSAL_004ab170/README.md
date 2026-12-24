# Proposal: used copies of ??_GCScriptThing (0x004AB170) and CScriptThing::IsAlive (0x004AB130)

By reader R5. Base text: origin/FullDecomp-C at 50ec1c5b13. No kit is built, nothing is claimed.

**Fault.** Fable.exe has one ??_GCScriptThing, 87 bytes, with ~CScriptThing written out in it. Our rows only declare ~CScriptThing, so their copy is 30 bytes and calls it.
**Cure.** One switch in engine/CScriptThing.h, off by default: `FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR_BODY` (patches/HEADER_CScriptThing.patch, 5 lines). The existing `FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR` also brings a copy constructor and an assignment, so it does not fit here. For 0x004AB130 the landed switch `FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE` is enough; the row's own IsAlive body goes out.

## Rows: 260 cured (ROWS.tsv: edit, patch, kit, holder)
| Kit | Rows | Order |
|---|---|---|
| C_STHINGDTOR_1 | 116, one #define each | first; brings the header patch |
| C_STHINGDTOR_2 | 130: 115 with one #define, 15 for 0x004AB130 | after it |
| C_SPAWNEDHDR_2, _3, _4 | 5, 4, 5 | after C_STHINGDTOR_1; patches/spawned_both has both kits' lines, so each row stands in one kit only |

Kit C_STHINGDTOR_1 can take 14 more rows from _2 if 130 is wanted.
Holder (WHO_HOLDS.tsv): 63 rows C, 197 free. **The 197 must be claimed before a kit is built.** None is in ED2_KEEPS.txt.

## Left out: 103 lines (LEFT_OUT.tsv, cause per row)
7 need no edit any more. 16 are cured by a larger edit of the row (patches/larger_edit, not in the 260 and in no kit). 80 are open.

## Overlaps (OVERLAPS.tsv)
R4's 30 rows: none. C_RESLOT_3: none of its five rows is cured here (00ef5200 stands in LEFT_OUT.tsv). C_STHINGDTOR_1 was planned only, this takes its name. C_SPAWNEDHDR_2 to _4: 14 rows, see above; their lists (130, 130, 129) are exactly the 389 rows of the scan for home 0x00CDD4C0.

## Proven
- Each of the 260 rows was compiled with its edit: own function unchanged, no other copy worse, the copy equal to the landed home. The 14 shared rows were compiled again with both lines.
- All 277 patches apply without fuzz.
- From the finished patches, 36 of the 246 one-kit rows drawn at random were compiled and read against Fable.exe itself: own function and copy equal in 36 of 36. The 16 larger edits: own function equal in all; copy equal in 15, not used any more in one.
- The check finds a fault: with the switch misspelt, 4 of 4 rows showed the unequal copy.
- Header: the macro name is new in rebuild/. 20 random users of the header gave the same object with and without the block. Switched on by force, 12 of the 20 changed or failed.

## Not proven
- The gate, the class table step, tests and full builds were not run. Which tests include these rows was not looked at.
- The larger edits were made by script: read them before use.
- The causes in LEFT_OUT.tsv marked "probable" or "not found" are open. Where it says "not tried", no trial was made.
- Many of the rows have other unequal copies (for example 0x00CDF160); this proposal does not touch them.

## Added by main, 2026-12-24
The header patch is void: `FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31` in engine/CScriptThing.h has the same body already (found by CB3). The kits set that switch.
