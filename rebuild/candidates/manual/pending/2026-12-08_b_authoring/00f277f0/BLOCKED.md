# 0x00F277F0 std::vector<CHeroSoulsCreatureDef>::_M_fill_insert -- BLOCKED (B12A run 2, 2026-12-08; 2 grades)
Primary exact; held by two emitted copies that are NEQ and have NO landed witness (2026-11-21 rule: leaf-bound, different -> held;
the 2026-11-24 debt route needs an object-identical landed copy, and there is none). Same class as 0x00D67890 (held for the
object-grouping build mode).

## Primary
- 00f277f0.cpp (= v/c0.cpp, park50 auth30b): `// Flags: /Og- /d2vol5`, `#pragma optimize("g",on)`, overlay
  FABLE_RETAIL_CHEROSOULSCREATUREDEF_IMPLICIT_DTOR (hdr/engine/CHeroSoulsCreatureDef.h): RELOCATION_MATCH 493. vt PASS (park50
  fill_test.cpp with today's opt-in names; omission LINK_FAIL). Strict vland PASS, no WARN -- misleading: pickany_vs_retail only lists
  ??0 (EQ) and _M_clear (EQ).
- The dtor must be compiler-generated: an inline user dtor (c0b) adds the own-vptr store -> DIFFER(501v493); retail 0x00F270D0 has no
  own-vptr store either (landed row note). So the header's declared `virtual ~CHeroSoulsCreatureDef();` is not retail's form for this TU.

## The copies (pk_row.py, $S/w22/b1208/00db3fa0/tools/, table t/comp.tsv; cmpcopy vs landed objects in wit/)
| copy | ours | retail | landed emitter |
|---|---|---|---|
| ?_M_insert_overflow (leaf-called) | 371 | 325 @0x00F27A10 | landed 0x00F27A10 (local STL model) emits 325, EQ retail |
| ??_GCHeroSoulsCreatureDef (vtable) | 54 | 30 @0x00F270B0 | landed 0x00F27060 emits 30 EQ (dtor declared out of line); landed 0x00F27650 emits 48 NEQ (existing debt) |

## One profile cannot give all three (compile-only probes, sizes fill / ??_G / overflow)
| setting | _M_fill_insert | ??_G | _M_insert_overflow |
|---|---|---|---|
| /Og- (budget path, vol 0) | 436 | 30 EQ | 279 |
| /Og- /d2vol3 / vol4 | 436 / 454 | 30 / 54 | 279 / 274 |
| /Og- /d2vol5-6 (row) | 493 exact | 54 NEQ | 371 NEQ |
| /Og- /d2vol8-12 | 493 | 54 | 397 |
| stock /O2 | 370 | 54 | 299 |
| park50 clear_extctor (copy ctor external) | 445 | - | 325 exact |
Also: /Os vol5-8, pragma t-off / g-off at TU end (template instances take the END-of-TU optimize state), g off around the copy ctor
(??_G 66, copy ctor 94 NEQ), g on only before the instantiation (475/84/319): none. park50 source-profiles.tsv: 48 more profiles.
Retail per-site pattern: primary expands the x_copy copy + dtor, calls the copy ctor in both loops; overflow calls the copy ctor at all
four sites and expands _M_clear; ??_G calls the implicit dtor. Fits a budget spent bottom-up per function with a callee-dependent body
check that differs between the compiler-generated ??_G and the template instances -- not reproducible with one vol / one pragma state.

## Other points for the coordinator
- c0's header does not say the /Og- /d2vol5 flags emulate an unidentified build setting (GOTCHAS 374 asks for that line).
- Landed 0x00F27A10 is a local STL model row; landed 0x00F270B0 carries the stand-in spelling
  ?CLandscapeBackgroundPatch_vector_deleting_destructor@@... (NAME_FIXES.tsv: ??_GCHeroSoulsCreatureDef@@UAEPAXI@Z, two sources).
- What would unblock it: an object-mode build of the retail object (0x00F27060..0x00F27B60 share one object) or a ruling that lets the
  row land with the two copies booked as debt against the landed exact emitters.
