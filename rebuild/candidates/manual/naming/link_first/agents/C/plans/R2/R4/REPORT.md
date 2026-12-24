# R4, second round: report at the pause (2026-12-24)
List: 1,520 rows. READY 838, NOEDIT 152, COMPILED 258, HAND 55, OPEN 217 (sum 1,520). Rows outside the list that must change together: READY 118, COMPILED 70, NOEDIT 8.
- **READY** (PLAN.tsv, 956 rows, 33 kits in KITS.tsv): patch applies on FullDecomp-C 58bd46f840, one by one and all READY patches together; own function equal, compiled with the header text of patches/headers; old name gone from the object; no used copy and no class table slot worse than in the landed object; callers of a renamed home are in the same patch.
- **COMPILED** (PLAN_COMPILED.tsv): text and patch exist, evidence column says what is missing: a class table slot that gets worse (68 rows, blocks/TABLE_SLOTS_WORSE.tsv), a home that must be renamed first (blocks/HOMES_TO_RENAME.tsv), callers without a text (62 rows, blocks/CALLERS_TO_EDIT.tsv), rows that see engine/CScriptThing.h (R5), two rows overtaken by C_IPTR_1 (0x007D09C0, 0x007D49E0), or a partner row.
- **HAND**: 51 rows wait for ruling RS6 (1) (per-file numbers), 4 rows were tried and failed (forms in the evidence column).
- **OPEN**: 54 class table rows (slots with addresses and names in blocks/CLASS_TABLES.tsv), the others names of called functions; tool passes only, except where a hand try is named.
## What closes most
Kits 01 to 09 need no header edit (700 rows). Then stlport/fable_containers.h (75 rows, 7 families: the sorts) and engine/CIntelligentPointer.h (41 rows; speed deleting destructors, the form can help R5 too).
## Pitfalls
- stlport/fable_containers.h: the edit only hides a forwarder that FABLE_RETAIL_STLP_SORT_FASTCALL_BODY repeats; five landed rows define that switch: compile them too.
- 84 READY rows need new catalog CompilerFlags (blocks/COMPILER_FLAGS.tsv). Descriptive lines: blocks/DESCRIPTIVE_NAMES.tsv.
- 18 READY rows keep a used copy that differed before (named in the evidence column): open work, not cured here.
- A row whose text another row includes: the includers stand in must_change_together; compile them again.
- Kits 04 (0x00B7C510) and 06 (0x00594E4D) hold one row each whose last claim is of A. Kits 32 and 33 hold rows of kits of A or C that have not landed: ask first.
## Not proven
No verify_and_land, no tests, no census, no link was run. The oracle tables (self_symbols, reloc_bindings) are not edited. Outside callers come from the call pairs of the match run, not from a new scan at this tip.
