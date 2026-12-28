# Copies of script destructors that differ from their home: what retail held (batch PAIR)

443 rows of ALL_WRONG.tsv hold a used copy that differs from one of twelve homes (00cdf160 00cddb10 004ab170 006e7bd0
006e7b80 00e241b0 00ef5b80 007e7520 006e7ab0 00cd27b4 00cd344a 00cdd4c0). Question: did retail's own object hold the same
differing copy, which lost at link time? Owner's rule: retail's own stay, others are fixed.
Answer: for the homes in the row's own object no (proved); for the two /O1 homes yes (that they differed is proved, the exact bytes are
likely); for 006e7bd0 46 bytes yes by an object-wide test (point 7), but rated open: Fable.exe itself keeps only one copy;
for the rest likely no.

## Evidence

1. **One object.** link.exe 7.10 keeps the first pick-any COMDAT and Fable.exe was linked without folding, so address order is
   link order. 00cd4450 to 00f28d90 is one object, `register_scripts.obj` (/O2); 00cbe09a to 00cd3da4 is `dene_scripting_tools.obj`
   (/O1). 424 of the 443 rows stand in the first, one (00cbfb7d) in the second.
2. **A home in the row's own object leaves no room for a second form.** 00cdf160, 00cddb10, 00e241b0, 00ef7ab0, 00ef5b80 and 00cdd4c0
   stand in register_scripts.obj. One object has one copy of a symbol. The rows' other forms (30, 39, 46 bytes ...) were never retail's.
3. **Where they come from.** VC7.1 compiles strong functions first, callees first; functions reached only through a class table
   (in-class Main, ??_G) come later. A strong Main makes ~CIsThingAlive exist before ??_G, which then calls it (30 bytes)
   instead of expanding it (45). Controlled test on 00ef71e0, 00ef7be0, 00ef80a0, same text, no inline control:
   inline Main: row EQUAL, 72 equal used copies, 0 wrong; strong Main: row different, 8 wrong copies.
4. **Retail's Mains are inline.** FableWin.pdb: all 780 `Main` of register_scripts.obj stand on lines of .hpp files.
5. **Default inliner.** 00d05a60 and 00ef71e0 are EQUAL with the plain flags /O2 /Oy; with /Og- and /d2vol6, 7, 8 or 9 both
   are different (00ef71e0's file: 17 to 29 wrong copies, homes of the same object among them). The /Og- /d2vol setting of
   some landed rows is therefore an emulation, not retail's setting.
6. **Size against speed.** The homes 00cd27b4 and 00cd344a are /O1 code; register_scripts.obj is /O2 and uses the same templates,
   whose bodies stand in headers. Its own copies could not have the home's bytes.
7. **006e7bd0: 46 bytes is what retail's object made, as far as a rebuilt unit can show it.** The first function of the object that uses the class is `CTargetForKey::Main` 0x00CE15E0
   (first use of the table 0x00CE1845). `g1/proof_006e7bd0.cpp` holds it with the other Mains of its quest (inline, through the class
   tables, /O2 /Oy, no inline control): 00ce15e0 is EQUAL (954 bytes) and the file's ??_G has 46 bytes. The compiler writes ??_G right after
   its first user; 00ce15e0 expands ~MovieBase and calls only the release, so ??_G does the same. Retail calls ~MovieBase whole first
   at 0x00D328A2, far behind. With 0x00E1ED50 in front (`g1/g8.cpp`, the unit of b2 Q14) ??_G has 87 bytes, but then
   00ce15e0 is different (919); CTraderToEscort stands far behind it in Fable.exe and is not the first user of this class.
   Left out: 00ce1280 and 00cdec40, and earlier scripts, which never use the class; the MK_*_SOUL Mains and the owner's Main in
   the file are not EQUAL yet; 00cdf430 and 00ce0600 were not compared.

## Verdict per family (script: `verdict.py [ROW...]`, reads ALL_WRONG.tsv, no compile)

Unit: a row or home with 0x00CD4450 <= address <= 0x00F28D90 is in register_scripts.obj, 0x00CBE09A to 0x00CD3DA4 in dene_scripting_tools.obj.
**First rule: home and row in the same unit = fix, whatever the size.** Only otherwise do the sizes count.

| home (bytes) | copies in the rows (bytes: lines) | verdict | level |
|---|---|---|---|
| 00cdf160 (45) | 30: 196, 46: 14, 39: 9 | fix | proved (point 2) |
| 00cddb10 (45) | 30: 28, 46: 3, 39: 1 | fix | proved (point 2) |
| 00e241b0 (84) | 14: 19, 25: 1 | fix | proved (point 2) |
| 00ef7ab0 (84) | 14: 8, 25: 1 | fix | proved (point 2): the analogy with 00e241b0 holds |
| 00ef5b80 (53) | 75: 10, 47: 2, 30: 1 | fix | proved (point 2) |
| 00cdd4c0 (35) | 76: 17 | fix | proved (point 2) |
| 00cd344a (123) | 125: 42 | stay | proved that retail's copy differed from the home (point 6); exact bytes likely |
| 00cd344a | 70: 5 (00d0f640 00d29880 00d45060 00dc1770 00e27e90) | fix | likely: made by the OUTOFLINE_DTOR switch of the handle |
| 00cd27b4 (19) | 78: 41 | stay | as 00cd344a 125 |
| 006e7bd0 (87) | 46: 170 | open | point 7 speaks for staying; no second copy can be shown in Fable.exe. Lead for a cure: the unit of 0x00E1ED50 makes 87 |
| 006e7bd0 | 30: 4 | fix | likely (declared-only destructor) |
| 006e7b80 (66) | 25: 86 | fix | likely: every form with a visible release gives 66; the landed late Main 00e20600 (14510 bytes) is EQUAL in a file whose copy has 66, though with about 20 `inline_depth(0)` regions |
| 007e7520 (87) | 30: 55, 28: 1, 81: 1 | fix | likely (declared-only destructor); 19 copies are gone in the drafts |
| 004ab170 (87) | 30: 37, 46: 4, 87: 1 | fix | likely (destructor without body, or strong Main); 17 copies are gone |
| 006e7ab0 (53) | none | | |

**Stand-in names.** 18 of the 46-byte copies call `??1CMovieImpPointer` or `??1CResourcePImp`. The bytes are right, the callee must be
`??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ` (0x006E7AB0). Such a copy stays, but the row needs the right callee name (`names`).

## Which copies may stay

In rows of register_scripts.obj: **00cd344a 125 bytes and 00cd27b4 78 bytes**; 12 rows hold nothing else (kind `not-wrong`).
006e7bd0 46 bytes: 62 rows hold nothing else that is wrong (kind `open`, field `likely`: `not-wrong`), 18 `partly` rows have only it left.
`may_stay.tsv` lists all three.

## Cure for the rest (clean C++; the Mains are unchanged in text)

- Main `inline`, reached through its class table by a small helper in an unnamed namespace (retail: RegisterMain takes Alloc's address). 21 rows use the real inline constructor (14: Alloc's address; 7: helper, 00d71b30 00dce230 in a loop).
- Predicates, `~CScriptThing` and the handle with their plain bodies from the shared headers; no declared-only destructors.
- Where a predicate's destructor is already compiled in retail (rows from 00e20600 on): `inline_depth(0)` at the end of its block,
  or, without any control, the landed file of the scripts that stand before (0x00E1ED50 or 0x00EF5FF0) included first.
- Where a `CScriptThing` local or temporary is destroyed and Fable.exe calls ~CScriptThing: `inline_depth(0)` there (00ef25e0 00ef2ba0).
- Rows with local stand-in classes: the shared headers in their place first (00ec46b0 00e4a060).
- 00e7c8e0 with its thin rows 00e7dfe0 00e7e020 00e7e060: in-class Alloc of CFishermanWasp and CFisherman as roots; ~CIsThingAlive is then made by
  the real CFishermanWasp::Main between ??_G and CFisherman::Main, as in retail.
- 00cdd4c0: existing switch FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY.

## How the build lets the right copy win

- `??_G`, `~MovieBase` and the template functions are pick-any by the compiler's rule: the home rows need no change of selection.
- The home's object must stand first in `rebuild/oracles/link_order.txt`. Measured places: 006e7b80 16768, 006e7bd0 16769, 004ab170 4335,
  00cd27b4 45651, 00cd344a 45694, 00cdd4c0 45837, 00cddb10 45851, 00cdf160 45889, 00e241b0 48761, 00ef5b80 51154. No row with a copy
  that may stay stands before its home. Nothing has to be reordered; new pairs get their line in `link_order_first.tsv`
  (today 223 lines for 006e7bd0, 86 for 00cd344a, **none for 00cd27b4**).
- **00cd27b4 cannot win today:** it is landed under the stand-in name `@FableDestVal_00cd27b4@4`; the copies are named
  `??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ`. It needs that name, then its lines.
- A copy that stays needs its line in DIFFCOPY_OK.txt and the address of its proof in the README (EXTRA_RULES).
- Mains that become inline change NODUPLICATES to ANY: HOME_CHANGE.tsv and the MAY list; `sl_rs.txt` has the source line of each.

## Not solved

- **Late Mains with movies (006e7b80, 25 bytes).** Retail expands ~MovieBase at some exits with the release 0x006E7AB0 called and
  calls the whole destructor at others (`mix.txt` has the order for 348 functions). With the release visible the copies are right but
  Main splits its exits differently; with it declared only Main is equal and the copy is 25 bytes.
  Tried without success: helper first, inline_depth per exit, /Og- /d2vol6 to 9, explicit or implicit destructors, other release bodies.
- **Strong members** 00e4e800 00e6ad20 00e6af20 00e7c010 00e86e60 00ec5010 00ed7320 00ed94d0 00ed9790 00edc980 00edcb80: in retail inline,
  their address is taken by an in-class Main or Init. Tried as units of that kind: 00e7c010 with CFisherman::Init (own bytes differ at 137),
  00edcb80 with CTOL_AcolyteGood::Init (differ at 4): the Init and the watchers want ~/copy of CScriptThing treated differently. Not cured.
- **`&&` Mains and And members.** All And members are cured (00ef6e40 and 00ef6ec0 as thin rows of 0x00EF5FF0). Four open rows have `&&`;
  tried by script behind 0x00E1ED50 (`front.py`, `fr/`): `untried.txt` has the recipe. 00e84b80: no wrong copy left, own Main 8844 bytes for 8848 (frame and one block order); 00e87030: pair copies right,
  two map copies wrong, own 13119 bytes; 00e4e800 00e86e60: own 3436 / 467 bytes for 3404 / 467: Fable.exe calls the And constructor 0x00E24760, the draft expands it,
  and a strong own function brings the 30-byte ??_G back; they need their spawning Main in the unit (00e84b80 starts FisticuffsChallenge, 00e4b5b0 CheckForBanditTollPaid).
- **00cbfb7d** (/O1 object, about 40 copies of /O2 homes): point 6 applies the other way round; not checked copy by copy.

Checked: check.py compiled 225 of the 229 drafts again (own bytes EQUAL; cured: no wrong used copy), try.py the 4 added last (00dc5f80 00dc93f0 00ea8f40 00f0fb70).
check2 reports only helpers in unnamed namespaces (163 lines).

## State of the 443 rows (PAIR.jsonl)

| kind | rows |
|---|---|
| cured | 155 |
| partly | 74, of these 18 with only 006e7bd0 (46) left |
| not-wrong | 12 |
| open | 202: 62 with only 006e7bd0 (46), 49 movie rows, 11 strong members, 80 others |

`left` names the copies and says whether the scripted search ran on the row; `untried.txt` lists the 20 rows it made no trial on and has the recipe for the unit cures.
