# Copies of script destructors that differ from their home: what retail held (batch PAIR)

443 rows of ALL_WRONG.tsv hold a used copy that differs from one of twelve homes (00cdf160 00cddb10 004ab170 006e7bd0
006e7b80 00e241b0 00ef5b80 007e7520 006e7ab0 00cd27b4 00cd344a 00cdd4c0). Question: did retail's own object hold the same
differing copy, which lost at link time? Answer: for three forms yes, for all others no. Owner's rule: retail's own stay.

## Evidence

1. **One object.** link.exe 7.10 keeps the first pick-any COMDAT and Fable.exe was linked without folding, so address order is
   link order. 00cd4450 to 00f28d90 is one object, `register_scripts.obj` (/O2); 00cbe09a to 00cd3da4 is `dene_scripting_tools.obj`
   (/O1). 424 of the 443 rows stand in the first, one (00cbfb7d) in the second.
2. **A home in the row's own object leaves no room for a second form.** 00cdf160, 00cddb10, 00e241b0, 00ef5b80 and 00cdd4c0 stand
   in register_scripts.obj. One object has one copy of a symbol. The rows' other forms (30, 39, 46 bytes ...) were never retail's.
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

## Verdict per family

| home | copies (bytes: lines) | retail's own? | level |
|---|---|---|---|
| 006e7bd0 `??_G` MovieBase | 46: 170 | yes, **may stay** | proved as the form the plain text gives: six EQUAL rows (00d05910 00d059b0 00d05a60 00d05fe0 00d06080 00d06130) make it without any control, and a small model in retail's order makes it; that the one copy in retail's object was this one and not the home's 87 bytes is very likely, not proved |
| 006e7bd0 | 30: 4 | no | fix |
| 00cd344a `_M_erase` of the cast map | 125: 42 | yes, **may stay** | proved that retail's copy differed from the home (point 6); exact bytes likely |
| 00cd344a | 70: 5 (00d0f640 00d29880 00d45060 00dc1770 00e27e90) | no | cause OUTOFLINE_DTOR of the scripted handle: fix |
| 00cd27b4 `~pair` of the cast map | 78: 41 | yes, **may stay** | as 00cd344a |
| 006e7b80 `~MovieBase` | 25: 86 | no | likely: every plain form measured gives the home's 66 bytes; 25 comes only from a declared-only `~CCountedPointer`. No row proves it with an EQUAL late Main (see below) |
| 007e7520 `??_G` ScriptedThingBase | 30, 28, 81: 57 | no | fix: declared-only destructor |
| 004ab170 `??_G` CScriptThing | 30, 46, 87: 42 | no | fix: destructor without its body, or a strong Main |
| 00cdf160 00cddb10 00e241b0 00ef5b80 00cdd4c0 | all | no | proved (point 2) |
| 006e7ab0 | none | | no line in the list |

**Stand-in names.** 18 of the 46-byte copies call `??1CMovieImpPointer` or `??1CResourcePImp`. The bytes are right, the callee must be
`??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ` (0x006E7AB0). Such a row stays wrong until the name is right.

## Which copies may stay

Exactly these three (home, size), in rows of register_scripts.obj: **006e7bd0 46 bytes, 00cd344a 125 bytes, 00cd27b4 78 bytes.**
`may_stay.tsv` lists every row and copy. 74 rows hold nothing else (kind `not-wrong`); 118 rows hold others too.

## Cure for the rest (clean C++; the Mains are unchanged in text)

- Main `inline`, reached through its class table by a small helper in an unnamed namespace (retail: RegisterMain takes Alloc's address).
- Predicates, `~CScriptThing` and the handle with their plain bodies from the shared headers; no declared-only destructors.
- Where a predicate's destructor is already compiled in retail (rows from 00e20600 on): `inline_depth(0)` at the end of its block,
  or, without any control, the landed file of the scripts that stand before (0x00E1ED50 or 0x00EF5FF0) included first.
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
- **00e7dfe0 00e7e020 00e7e060** need the real CFisherman::Main 0x00E7C8E0 in the file.
- **Strong members** 00e4e800 00e6ad20 00e6af20 00e7c010 00e86e60 00ec5010 00ed7320 00ed94d0 00ed9790 00edc980 00edcb80: in retail inline and
  reached from the quest's in-class Main; not curable alone.
- **00cbfb7d** (/O1 object, about 40 copies of /O2 homes): point 6 applies the other way round; not checked copy by copy.
