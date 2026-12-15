# tools02f: label maps that survive an Option S merge, agree_std predictions, ?A0x-agnostic gates, and link and 6b checks that see extra copies

Five patches against origin 5731b4d424. Each passes `git apply --check`, and all five apply together. Nothing changes until the
coordinator applies them.

| patch | file(s) | what | origin |
|---|---|---|---|
| `01_lmap_section_leaf.patch` | `coordinator/kit/lmap.py` | `$L` labels are keyed by the section's leaf, not its index | G06-1 |
| `02_respell_batch_agree_std.patch` | `naming_batch/respell_batch.py` | the move prediction allows agree_std | G05-2 |
| `03_land_check_definers_gained_anon.patch` | `coordinator/kit/land_check.sh`, new `coordinator/kit/lnk_gained.py` | steps 7 / 7b count definers gained on an existing clash; steps 3 / 3b compare table spellings up to the `?A0x` hash | S2_SUBDEF-4, S2_SUBDEF-2 |
| `04_strongdef_noduplicates_home.patch` | `coordinator/kit/strongdef_check.py` | 6b: a new pick-any copy of a NODUPLICATES home's self stops; landed Leaf lines count as selves | S2_SUBDEF-4 |
| `05_anon_hash_leafeq_tables.patch` | `coordinator/kit/leafeq.py`, `naming_batch/apply_table.py` | LEAFEQ and the table apply normalise `?A0x` hashes | S2_SUBDEF-2 |

`test_tools02f.sh WT [OUT]` replays each case with and without its patch and prints `TEST_TOOLS02F_OK` (`logs/test_tools02f.log`).
Use `PARTS="A C D E F"` to skip the slow G05 replay (B, two tracker runs). `G05_kit.tsv` is the G05 kit input that B replays.
`census_b/` holds four census entries: the G05 homes 0x008AF120 / 0x00990A10 / 0x00A80C20 / 0x00AD3440 for their 1a84ed39f7 text. The
lane cache has since dropped those text versions, so B builds a private cache (hard links of the lane cache plus these files); the lane
cache itself is only read. They were written by `$S/census/drv.py` into a private copy.

Regression: with all five patches applied, kits G06 (at e4bc2eeaa3) and G07 (at 579bff8807) were re-gated and still print
`KIT_G06_GATES_PASS` / `KIT_G07_GATES_PASS` (`logs/land_check_G0*_patched.log`). G06's 6b now reads 86 self hits instead of 48
(the Leaf selves), with 0 clashes; its 7d LEAFEQ for 0x0074B2B0 passes with the regenerated label lines as well as its pinned ones.

## 01 lmap.py: keyed by section leaf (G06-1)
`lmap.py` mapped a HEAD `$L` label to the new object's label at the same (section index, value). An owner port that adds sections ahead
of the leaf, such as an Option S unit merge, shifts every index, so lmap mapped nothing. 7c / 7d then failed on renumbered jump-table
labels; G06 had to pin 10 label lines in LEAFEQ.tsv.

A section is now keyed by:
1. the external its COMDAT defines at value 0 (its leaf);
2. for an associative COMDAT (selection 5, EH / unwind data), the key of the section it follows;
3. only for a section with neither, its index.

Test A:
- on 0x0074B2B0 before G06 against the G06 unit, unpatched gives 0 lines and LEAFEQ FAIL; patched gives 10 lines and LEAFEQ PASS with no pinned line;
- on the other 9 G06 / G07 owner pairs, the patched lines include every unpatched line.

## 02 respell_batch: agree_std prediction (G05-2)
The prediction allowed only agree_pdb. A respelt target whose one spelling is an STL or compiler name that no PDB set spells now
predicts agree_std, through the tracker's own `naming_status.is_std`. Test B replays G05 at 1a84ed39f7:
- unpatched: 0 predicted moves and 4 tracker mismatches;
- patched: the 4 `split_unknown -> agree_std` moves, and the tracker check matches.

## 03 land_check.sh steps 7 / 7b: definers gained (S2_SUBDEF-4), and steps 3 / 3b up to the hash
**Definers gained.** Steps 7 and 7b compared the LNK2005 symbol sets only. A kit that adds copies to a clash HEAD already has
therefore read "0 gained"; S2_SUBDEF did this on GetSubDef<CMazeBattleDef> and <CTavernGameCoinBaseDef>.

The new `kit/lnk_gained.py` reads both definers of every LNK2005 line (the reporting object and the `already defined in` one). It
prints:
- each new symbol;
- for a symbol both links list, each definer the new link adds (`symbol<TAB>+object`).

Objects are compared by basename, and an Option S thin row's object counts as its parent's. Symbols in step 6b's
`NEXTFIX_SYMBOLS.txt` (patch 04) are reported to `LINK_excused.txt` and not counted.

Test E:
- on S2_SUBDEF's own owner-link logs, the symbol-only comparison gives 0 and lnk_gained lists the binders added to both GetSubDef clashes;
- on synthetic logs, it checks the thin-row mapping and the excused symbols.

**Up to the hash.** Steps 3 (the "already in the table" filter) and 3b (the residual census's table lines) now compare spellings with
the `?A0x` hash digits normalised. The EXTRA_RULES ruling (5731b4d424) has committed text hold the normalised form.

## 04 strongdef_check.py: NODUPLICATES homes (S2_SUBDEF-4)
6b's first pass deferred every hit on a declared definer (DEFINERS / OWNER_DEFINERS) to the link. The link could not show the clash when
HEAD already listed the symbol. It also missed homes that have no graded self_symbols line: 0x008C3510 and 0x008F00F0 have none, so 6b
never compared their copies.

Now:
- A landed row's full `// Leaf:` counts as its self when it has no graded line.
- A NEW pick-any copy (the row's HEAD object lacked it) of a self whose home defines it NODUPLICATES (selection 1, or a plain section)
  stops as CLASH, declared definer or not.
- The EXTRA_RULES exception (S2_SUBDEF-4 ruling) applies when the copy's bytes and relocations are identical to the home's (comdat_cmp
  `size` / `bytes` / `relocs` same) and the home address is in the kit's new `HOME_FIX_NEXT.txt`, meaning its selection fix is the
  agent's next kit. The line is then NEXTFIX, and its symbol goes to `NEXTFIX_SYMBOLS.txt` for steps 7 / 7b.

Test F, S2_SUBDEF's four rows at BASE with its staged sources:
- unpatched: exit 0, with no GetSubDef line at all;
- patched: CLASH on both GetSubDef symbols (three copies);
- patched with `HOME_FIX_NEXT.txt` (008c3510 008f00f0): NEXTFIX and exit 0.

**S2_SUBDEF is affected:** gated with this patch, it needs `HOME_FIX_NEXT.txt` naming 0x008C3510 / 0x008F00F0. Without it, 6b stops as
the ruling intends.

## 05 leafeq.py and apply_table.py: `?A0x` (S2_SUBDEF-2)
**leafeq.py** normalises the 8 hex digits after `?A0x` through objeq_rename's `N()`, in:
- the head and new leaf arguments;
- the map lines;
- the leaf lookup.

The `?A0x` token itself stays, so a leaf moving into or out of an anonymous namespace still fails.

Test C uses 0x00857250's anonymous leaf, compiled from two source paths (two hashes), with both leaves passed under a third, pinned hash:

| case | result |
|---|---|
| unpatched | FAIL |
| patched | PASS |
| patched, the normalised `?A0x@` form | PASS |
| a different leaf | FAIL |
| the anonymous leaf against its named twin | FAIL |

**apply_table.py** looks a (symbol, target) pair up exactly first. If that misses, it tries the same spelling up to the hash, but only
when exactly one table spelling matches. Test D:
- a delete written with another hash applies;
- an add of the normalised form is a duplicate;
- two table spellings that differ only by hash stay ambiguous, and miss.

**Step 8 needed no change.** The tracker already merges `?A0x` variants of one address (naming_status `anonymous_aliases`), and
EXPECTED_MOVES holds addresses, not names.

**K01's two held `?A0x` lines are not released.** Their hold reason is "respell to the exe RTTI / PDB hash first", a naming decision, not
a gate's exact match. Under the ruling they would land in the normalised form, and that is K01's call.

## Not changed
- The PROCESSES branch of NScreenEffect_CScreenEffectPriorityStack.h orders ICustomProcessInterface's virtuals as `~, Process, OnErase,
  ResetToDefault`. Its comment says only OnErase is proven. The retail vtables 0x0127803C / 0x01278014 / 0x01278028 put ResetToDefault
  in slot 1, OnErase in slot 2 and Process in slot 3 (the landed rows 0x00880EC0 / 0x008809F0 / 0x00880A10, 0x00880AE0 / 0x00880D50 /
  0x00880E00). Its leaf-only users do not depend on the order. G08 uses the proven order in the FULL branch.
