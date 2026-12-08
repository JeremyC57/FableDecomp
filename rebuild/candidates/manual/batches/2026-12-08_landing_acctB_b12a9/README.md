# B12A run-9 landing, 2026-12-08 (Account B): three quest-script rows

All RELOCATION_MATCH + test PASS (each test fails on a broken copy), strict headers, no WARN / RELOC lines.

**0x00DC93F0 CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton::Main** (12 grades; flag `/d2inlT75`). From b24b's FableWin-text
draft (for-scope form on both loops, `cut_scene`, `count`). The last residue was three implicit CScriptGameResourceObjectScriptedThingBase
assignment sites scoring exactly the default inline threshold (74), so they stayed calls; the per-row flag /d2inlT75 (owner 2026-11-08,
preference 2; the smallest value that works) plus the existing row-local inline_depth(0) CSpawnedFunc1 ctor device closes it
(`// Inline-budget:` line). Cleanups onto header opt-ins (EMPTY_SCRIPT_THING_CLEANUP_PASS31, MURDER_GUARD_MOVIE_PIMP_DECL_P50, STLP_MAP_INDEX /
TREE_MERASE decl-only). `cut_scene` is a dead local evidenced by FableWin only; kept under `// Inferred:` (both variants match).

**0x00F0A960 CQ_AmbushTradersScript::CAT_BanditContact::Main** (21 grades; stock flags). CISTHINGALIVE_CALLED_THING_COPY + CPREDICATEBASE_NOVTABLE
(the 0x00EE3140 form), FableWin's for-scope main loop, and the movie ctor left compiler-generated (retail expands one site, calls 0x006E7B60 at
the other). Local enums / globals / Compare specialisation replaced by shared headers. Each inline device was removed one at a time on the
final text; all are needed (`// Inline-budget:` line). Opt-in: engine/CQ_AmbushTradersScript.h (A-area header, add-only)
FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_BANDITCONTACT; all 19 landed includers regrade RELOCATION_MATCH / MATCH.

**0x00DF5000 CQ_TentacleKrakenBossFightScript::PhaseOne** (11 grades; stock flags). b24e's FableWin-text draft on the repo's KRAKEN_PUSH_BACK /
KRAKEN_THING_MEMBERS opt-ins; matched on the first grade. Defined out of line on the header's default declaration; the header's in-class
FABLE_RETAIL_KRAKEN_PHASE_ONE_PASS31 body has no landed user and is not used.

**Pick-any.** 0x00DC93F0 and 0x00F0A960 call the 25-byte `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` copy, which differs from retail
0x006E7B80. Landed as debt under the 2026-11-24 identical-HEAD-copy rule: (1) the coordinator compared it at object level with landed
0x00D62480's copy built from today's tree: equal bytes, relocation symbols and COMDAT selection (2), for all three rows; (2) both copy-EQ
texts move the leaf (DC93F0: DIFFER(4536v4507); F0A960: DIFFER(1968v1985)), recorded in the NOTES; (3) every other leaf-called copy is EQ; (4)
`// Pick-any:` lines, and both rows (plus 0x00DF5000, not leaf-called) are added as emitters on T3_PORT_QUEUE's nf340 0x006E7B80 line.
Unreferenced differing copies already bound at HEAD (debt): clear 0x00CD3699, ReleaseData 0x007E70E0, ~CSpawnedFuncBase 0x00CDD4C0,
CBasicString<char>::operator== 0x004115A0. 0x00CD344A carries a pre-existing binding split (four stand-in spellings against the STLport
_Rb_tree::_M_erase symbol): NAME_FIXES_00dc93f0.tsv, queued.
