> **In the repo (2026-12-19):** the generator scripts, `env.sh` (input paths; point them at your own retail exe, the debug exes and PDBs, and a clean worktree), the run logs, and the count-only tables (`COVERAGE.tsv`, `*PRECISION.tsv`, `LIBRARY_COVERAGE.tsv`, `*_summary.json`) from the run at 7eefa5473e. The map itself (`out/map_part*.tsv.gz`, the pair files and the NEW_FOR_OPEN / DISAGREE lists) is PDB-derived and stays out of the repo (CLAUDE.md: never commit PDB-derived bulk dumps). Regenerate it with `. ./env.sh && ./gen_map.sh out` (about 8 minutes cold).

# Retail symbol map

**Phase 1 update (2026-12-18, tracker at 2bf9c8c358).** This section is current; the sections after it describe the first cut
(85740b14d6) and keep its design text. Everything in `out/` is PDB-derived: scratch only, never commit.

## 0. Phase 1 result

**Generator:** `. ./env.sh && ./gen_map.sh out` (one script; inputs are the variables in `env.sh`). About 8 minutes cold, 32 s with
the cache warm. `./gen_map.sh out_hold 15` runs the same pipeline with 15 % of the tracker's `agree_pdb` seeds withheld and writes
the precision tables. Stages: `match_bytes.py` (exact masked bytes), `match_fuzzy.py` (unique shape), `match_vt.py` (retail RTTI +
vftable slots in both donors), then three rounds of `match_prop.py` (Ego_r reference propagation), `match_fw.py` (FableWin call
order) and `confirm.py` (the candidate's own references checked in both donors), then `combine.py`.

**Coverage, before -> after** (addresses with a name at that tier). Sources are now counted by **evidence family**: `vt`, Codex's
`cdx` and the repo's `rtti` labels are one family ("vftable slot / RTTI position in a donor"), so they no longer add up to P3.
The before column (first cut, 85740b14d6) counted them separately and counted exact-bytes-alone as proven, so only the totals compare.

| Tier | Code before | Code after | Data before | Data after |
|---|---:|---:|---:|---:|
| P3 (three families, the tracker's `agree_pdb` counts as one) | (6,300) | 932 | 0 | 716 |
| P2 (two families) | (7,761) | 13,413 | 740 | 1,725 |
| P1 (one family measured >= 99 %, name in a PDB set) | (21,127) | 22,011 | 4,588 | 12,788 |
| LIB | 1,091 | 1,087 | 0 | 0 |
| STD | 4,649 | 4,572 | 322 | 317 |
| **proven tiers total** | **40,928** | **42,015** | **5,650** | **15,546** |
| DESC (best guess, no proven source) | about 1,950 | 1,856 | about 750 | 753 |
| CAND | about 3,000 | 2,564 | about 3,100 | 3,196 |
| CONFLICT | 120 | 281 | 16 | 24 |
| OPEN (tracked, no name) | 14,115 | 12,963 | 866 | 708 |

Code: +1,087 addresses at a proven tier (after demoting about 100 that rested on exact bytes or a FableWin vote alone). Data:
+9,896, almost all RTTI objects (vftables, object locators, type / hierarchy descriptors) that the retail image names by itself.
Untracked (unlanded) addresses at a proven tier: about 340 code + 178 library, about 10,800 data. By source: `out/COVERAGE.tsv`.

**Sources added in phase 1**

| Source (tag) | What it is | Addresses | Measured precision |
|---|---|---:|---|
| `vt` rt7/rt4/rt0/rt3/rt2 | retail RTTI: complete object locator -> vftable -> class; the exact spelling must be a public of Ego_r.pdb or FableWin.pdb (multiple-inheritance suffix resolved from the base class array) | 2,665 locators, 2,480 vftables named, 12,409 data rows | 2,288 / 0 against the tracker |
| `vt` vs2 / vsW | slot i of a retail vftable = slot i of the same-named donor vftable, equal slot count; vs2 = both donors give the same name | 9,815 + 49 code | 8,297 / 0 and 26 / 0. Same evidence family as the tracker's own slot names, so this is agreement of two derivations |
| (rejected) vp* | same, common prefix when slot counts differ | 3,042 | **37 %**: never a name |
| `cf` (confirm.py) | a weak candidate "X is N" is promoted when every named thing retail X references is referenced by the donor function N (Ego_r, FableWin with thunks resolved, or both) | 1,942 code | holdout, candidates of my own rules: 542 / 1 (**99.8 %**); candidates only Codex's review tier proposed: 176 / 1 |
| `fwe` (match_fw.py) | FableWin call-order gap vote that the Ego_r propagation names the same | 180 code | 151 / 2 and 44 / 1 in two runs: too few cases, so **a candidate alone**, a second family when it agrees |
| `fw` | FableWin gap vote alone | 295 candidates | 94 % / 85 %: candidate |
| PDB statics | `S_LDATA32` / `S_GDATA32` names for donor data with no public (written `static <name>`, undecorated; never a decision spelling) | 21 P1, 111 CAND | by the vote class of the reference that placed them |
| `lib` / `libm` / `libx` | committed `library_signatures.tsv` + `vendor_signatures.tsv` | see below | 821 / 0 against settled tracker names |

**Precision on the holdout** (15 % of the tracker's `agree_pdb` seeds withheld through the whole fixpoint; `out_hold/HOLDOUT_TIERS.tsv`):

| Final tier of a withheld address | Recovered | Wrong | Precision | Tier |
|---|---:|---:|---:|---|
| P3 / P2 (two or more families) | all | 0 | 100 % | proven |
| P1 by `ref` (strong position votes / shape-confirmed) | 275 | 0 | 100 % | proven |
| P1 by the slot family (`vt`, `cdx`, `rtti` in any mix) | 1,718 | 0 | 100 % (`cdx` is not a true holdout: Codex saw the tracker) | proven |
| P1 by `cf` | 592 | 2 | 99.7 % | proven |
| `byt` alone (exact bytes / unique shape) | 45 | 4 | **91.8 %** | **demoted to candidate** (it was proven in the first cut) |
| `fwe` alone | 44 | 1 | 97.8 % on 45 cases | candidate |
| CAND `ref2` (2+ referrers, order assumed) | 178 | 8 | 95.7 % | candidate |
| CAND `cdxr` (Codex review tier, after `cf` took the confirmable ones) | 138 | 7 | 95.2 % | candidate |
| CAND `fw` | 52 | 9 | 85 % | candidate |
| CAND `ref1` (after `cf`) | 134 | 96 | 58 % | candidate |
| CAND `refx` (contested) | 26 | 116 | 18 % | evidence only |

The holdout scores `agree_pdb` addresses, the easy population. **Check on open records:** where the tracker already holds an
evidence target for an open record (`pdb_spelling` or `rtti`), the map's proven-tier name agrees 2,408 times and differs 16 times
(99.3 %): `vt` 1,114 / 0, `ref` 692 / 8, `cf` 385 / 7, `byt`+second family 188 / 0. Several of the 16 are donor folds (`_Tidy` v
the destructor, a template instance v its base).
Per vote class: `out_hold/PRECISION.tsv` (Ego_r), `FW_PRECISION.tsv`, `CF_PRECISION.tsv`; `out/VT_PRECISION.tsv`.

**Libraries** (`out/LIBRARY_COVERAGE.tsv`). The lane holds only the VS 2003 libraries, the WinDDK import libraries and the LZO 1.08
tree. **No GameCODA `.lib`, no D3DX, Bink, strmbase or STLport binary is on the lane, and the committed oracle tables hold zero
GameCODA lines**, so GameCODA contributes nothing here. The repo's `libsig_scan.py` already scanned every linked library; I added
no new scan. "Proven" = `confidence high`, whole section, relocations resolved, unique or pinned (lib_verify grade). "Very likely"
= a unique medium match that a second source or the tracker's own name agrees with; it stays a candidate with basis
`sdk:vendor signature`. A medium match nothing else supports, or a pattern with several retail copies, is never a name.

| Library | Matched | Proven | Very likely | Medium, unconfirmed | Ambiguous | Tracker agree / disagree |
|---|---:|---:|---:|---:|---:|---:|
| vs2003rtm msvcrt / msvcprt / kernel32 | 271 | 271 | 0 | 0 | 0 | 266 / 0 |
| import libraries (user32, winmm, wsock32, imm32, ...; per library in the file) | 166 | 166 | 0 | 0 | 0 | all / 0 |
| d3dx9_25.lib (committed lines; lib not on disk) | 11 | 11 | 0 | 0 | 0 | 1 / 0 |
| strmbase (DirectX 9.0c SDK Summer 2004) | 588 | 471 | 27 | 40 | 50 | 227 / 1 |
| libvorbis 1.0.1 | 142 | 117 | 12 | 9 | 4 | 92 / 0 |
| zlib 1.2.1 | 64 | 52 | 9 | 3 | 0 | 50 / 0 |
| libogg 1.1.1 | 55 | 42 | 11 | 0 | 2 | 37 / 0 |
| LZO 1.08 | 25 | 24 | 1 | 0 | 0 | 19 / 0 |

STLport is header code compiled into the game's own objects, so it has no library signature; its names come from the PDB
sources. Ego_d is spelling evidence only (Ego_d.exe is a 23 KB stub).

**Disagreements** (`out/DISAGREE_RANKED_00.tsv`, 305 rows, ranked by class; families counted once):
- 3 best-guess names where two evidence families give one PDB name: 0x006C2710 `?Update@CLevelLoader@@AAEXXZ`, 0x006E2CB0
  `?OnSerialise@CTCTalk@@UAEXAAVCPersistContext@@_N@Z`, 0x007E88F0 `?OnSerialise@CTCDCameraPoint@@...`;
- 121 best-guess names where one proven-tier family gives a PDB name (14 of them by two slot sources, e.g. 0x008D6650..80
  `GetOutOfAction*` -> `GetParticleEffectIndex` / `GetModeDurationSeconds`, 0x00916A50 `Get` -> `operator()`);
- 39 settled PDB names against one source (mostly retail folds / alias sets), 119 std / compiler names against a source,
  18 wchar_t-spelling-only, 5 where the sources disagree with each other.

**The 385 figure, re-measured with the identical join** (`../tools/new_names_join.py`; leads = open lane records with a proven-tier name):

| Lane | Leads before | Leads after | Pass `decisions_check` | Restates a known target | "New" before | "New" after |
|---|---:|---:|---:|---:|---:|---:|
| CODEX | 160 | 254 | 248 | 22 | 153 | 232 |
| A | 1,285 | 1,612 | 1,607 | 1,298 | 143 | 314 |
| B | 366 | 651 | 625 | 570 | 35 | 81 |
| C | 449 | 662 | 657 | 559 | 54 | 103 |
| all | 2,260 | 3,179 | 3,137 | 2,449 | **385** | **730** |

What "new" means, split (all four lanes): **46** records have no target anywhere; about **670** have only the assign file's working
spelling (`target_or_best`, a decorated best guess with no PDB evidence in the tracker) and the map gives a different, PDB-set
name; **16** contradict an evidence target (listed above as the 99.3 % check). By source of the 730: `cf` 247, `ref` 243, `vt` 97,
`byt`+second 77, `lib` 35, `cdx` 31. The same split applies to the old 385. 652 of the 730 are signature changes (ports).

**Caveats.** Retail function extents come from Codex's frozen `starts.tsv.gz`; a refresh after a census does not update them
(replace `STARTS_GZ` with the repo partition when one is exported). The holdout uses the tracker as truth. `cdx` / `cdxr` cannot
be held out. Static data names are undecorated. The exact-bytes and shape stages were re-run from scratch after the script
edits and reproduce the earlier pair files; the feature and PDB caches were built this session. Not done: a wider FableWin
propagation (the gap rule is strict: 693 voted addresses), GameCODA from a `.lib`.

---

# (first cut) Retail symbol map: assessment, design, first cut (2026-12-17)

Scratch only. Everything under `out/` is derived from the PDBs and the executables: **never commit it**. Base: FullDecomp 85740b14d6.
Inputs used: retail `Fable.exe` (`$FABLE_EXE` of `$S/wine/env.sh`), `ego_r.exe` + `Ego_r.pdb` (`$S/dl/debug_owner/`), the repo tables
named below, and (as data only) Codex's `retail_map/results/` and `retail_map/starts.tsv.gz`. FableWin / Ego_d were not matched by
code in this cut (section 4, next steps). `capstone` 5.0.9 and `pefile` were installed from PyPI into `codex_review/pydeps`.

## 1. What exists today

| Source | Coverage | Precision (how measured) | Notes |
|---|---|---|---|
| **Tracker** `naming/status/NAMES.tsv` | 65,237 addresses (code and data): 36,733 `agree_pdb`, 5,840 std / proc, 2,757 descriptive, 19,907 open | The reference. 14,166 of the 36,733 `agree_pdb` names are confirmed here by one or two sources that do not read the tracker's spelling of that address; 37 disagree (0.26 % of the 14,203 checked), of which 13 are the `G` / `_W` wchar_t spelling only | Only landed rows; nothing for the about 44,000 retail functions that are not landed. A name is a spelling the objects bind, not a placement proof |
| **Codex `retail_map`** (`retail_symbols.tsv`) | 9,846 "automatic" function names; 7,476 more in a probable / review tier | 9,047 of 9,047 equal on the `agree_pdb` records it overlaps (my recount; Codex quarantined 5 differing ones first, so 9,047 / 9,052 = 99.94 % before that). Against my independent sources: 455 agree, 6 listed as conflicts, of which the 3 inspected are the tracker (not Codex) disagreeing with both | Functions only, no data. 91.9 % of it restates `agree_pdb`. Its new content: 426 `rtti_identified`, 139 `agree_unverified`, 77 `standin`, 76 `split_fixable`, 57 untracked, 20 `agree_descriptive`, 4 `split_unknown` = 799 addresses, 484 of them confirmed by a second source here. Method is vtable slots and string literals in two donors, so it sees only virtual or literal-using functions |
| **Ghidra labels** `ghidra_out/labels_*.tsv`, `rebuild/manifest/functions.tsv` | 54,124 labelled addresses; 58,679 manifest functions (49,178 "accepted" names) | Not measured separately: the tracker supersedes them for landed rows. They are display names (`Class::Method`), not decorated names, so they cannot be compared spelling for spelling | Useful as a hint column only; `labels_rtti_port*.tsv` (6,653 decorated names from RTTI slots) is used as a source below |
| **Library signatures** `rebuild/oracles/library_signatures.tsv`, `vendor_signatures.tsv` | 448 CRT + 874 vendor lines (strmbase 588, vorbis 142, zlib 64, ogg 55, LZO 25) | High-confidence lines only are used (1,091 addresses) | GameCODA 2.10 is not in the table yet; Codex matched 49 publics from its own copy of the SDK objects (`round18/placement/`) |

Overlap and conflict in one line: the three name sources agree almost everywhere they overlap; the value of a combined map is
(a) names for addresses the tracker has open or does not track, (b) a second, independent placement source for "proven", and
(c) a short list of real disagreements.

## 2. Design: one authoritative map

**One row per retail address** (code or data): `address  name  kind  tier  sources  tracker_status  tracker_symbol_if_other  conflict`.
The name is the exact decorated spelling. One address has one name; a donor fold (several PDB names at one donor address) is kept as
an alias set and the tier gets the suffix `a` until a referrer or the tracker picks one.

**Matching each source to retail**
1. *Exact masked bytes* (`match_bytes.py`): zero every in-image 32-bit displacement / immediate and every E8 / E9 rel32, compare the
   donor function's whole length at every retail start. Tier B1 (unique both ways), B2 (confirmed by a matched referrer).
   Result: only 1,370 pairs. **Ego_r is the same code base with different class layouts and codegen**, so exact bytes rarely survive:
   of 23,664 tracker-settled functions that exist in Ego_r, 22 % have the same instruction shape and 36 % differ by more than 10 % in
   instruction count. Any plan that expects "PDB RVA to retail by byte match" to cover the exe is wrong for this donor.
2. *Instruction shape* (`match_fuzzy.py`): mnemonic + operand shape with displacements and immediates dropped, unique on both sides.
   1,352 seeds. Cheap (21 s), low yield for the same reason.
3. *Anchored reference propagation* (`match_prop.py`): **this is the method that works.** Seeds are the tracker's settled PDB names
   whose spelling sits at exactly one Ego_r address (34,001) plus the shape seeds. Each seed pair votes for what it references: call
   targets in order and data references in order. 75 % of settled pairs have the same number of call sites, so order alignment holds.
   Accepted targets become seeds (fixpoint, 4 rounds, 22 s for the whole exe on 4 cores).
4. *Vtable slots and literals in two donors* (Codex `retail_map`): independent of 3, taken as a source as it stands.
5. *Library signatures* (`libsig/`): COFF section match with relocation checks, already in the repo.
6. *RTTI* (`labels_rtti_port*.tsv`), and the tracker itself.

**Measured precision of the propagation** (leave-one-out against the tracker: for each settled address, do its referrers' votes name
the tracker's symbol? `out/PRECISION.tsv`):

| Vote class | Code agree / disagree | Precision | Data agree / disagree | Precision |
|---|---:|---:|---:|---:|
| position-exact vote(s), uncontested (`v*s`) | 1,286 / 6 | 99.5 % | 731 / 4 | 99.5 % |
| order-aligned, target shape equal (`S1` / `S2`) | 833 / 4 | 99.5 % | - | - |
| order-aligned, 2+ referrers (`v2c`, `v3+c`, `v3+c~`) | 1,288 / 40 | 97.0 % | 157 / 2 | 98.7 % |
| order-aligned, 1 referrer (`v1c`) | 3,189 / 546 | 85.4 % | 900 / 46 | 95.1 % |
| contested (`!`) | 104 / 90 | 54 % | 36 / 26 | 58 % |

Some "disagree" lines are the tracker being wrong or retail folding two functions, so these are lower bounds.

**Tiers and the project rules**
- `P3` / `P2`: three / two placement sources agree (the tracker's `agree_pdb` counts as one). This is the rule's "two sources": **proven**.
- `P1`: one placement source of measured precision >= 99 %, and the name is in a PDB name set: usable as proven under the one-PDB
  ruling, noted as one source. `P1a` / `P2a`: an alias set, a choice is still needed.
- `LIB`: library signature (grade `toolchain_library`). `STD`: tracker std / compiler names.
- `DESC`: tracker best-guess name with a `descriptive_names.tsv` line and no proven source. A proven source replaces it (conflict list).
- `CAND`: only a 97 % / 85 % vote, a Codex review-tier name or an unverified proposal. **A lead, never a landing basis by itself.**
- `CONFLICT`: sources disagree (kept, with every side). `OPEN`: tracked, no name from any source.
- Never in the map: stand-in spellings, donor-only compiler-local names, a name already bound at another retail address unless the
  PDBs really share it (`SHARED_PDB.tsv`).

## 3. First cut on real data (`combine.py`; `out/map_part00..07.tsv.gz`, 70,510 rows)

| Tier | Code | Data | Total |
|---|---:|---:|---:|
| P3 | 6,300 | 0 | 6,300 |
| P2 (+P2a) | 7,761 | 740 | 8,501 |
| P1 (+P1a) | 21,127 | 4,588 | 25,715 |
| LIB | 1,091 | 0 | 1,091 |
| STD | 4,649 | 322 | 4,971 |
| DESC | 1,939 | 760 | 2,699 |
| CAND | 2,494 | 3,622 | 6,116 |
| CONFLICT | 120 | 16 | 136 |
| OPEN | 14,115 | 866 | 14,981 |

Named at a proven tier (P / LIB / STD): 46,578 addresses. Retail has about 102,000 function starts (partition), and 40,927 of the 46,578 are code addresses (5,650 data), so roughly 40 % of
functions carry a proven-tier name today and the rest is the unlanded tail plus the 14,115 open records.

**What is new against the tracker** (`out/NEW_FOR_OPEN_00..02.tsv`, 3,138 rows; `out/map_summary.json` has the full cross table):
- open tracker records that get a proven-tier name: `rtti_identified` 1,005, `split_fixable` 846, `split_unknown` 212,
  `agree_unverified` 207 (+69 LIB), `standin` 113, `rtti_conflict` 50;
- open records with a candidate only: `split_fixable` 1,161, `split_unknown` 896, `agree_unverified` 188, `standin` 85;
- **untracked addresses** (not landed): 1,321 at a proven tier, 3,774 candidates, 178 library.

**By lane** (open records of `plan5/assign/<lane>/` that get a name):

| Lane | Open | Proven tier | Candidate | No name |
|---|---:|---:|---:|---:|
| A | 2,329 | 1,294 | 471 | 562 |
| B | 5,868 | 391 | 931 | 4,546 |
| C | 2,454 | 490 | 607 | 1,357 |
| CODEX | 4,773 | 169 | 230 | 4,373 |
| parked | 2,057 | 61 | 26 | 1,970 |

The map helps lanes A and C most. **It does little for Codex's lane (8 %)**: libpk and the audio SDK have almost no Ego_r PDB names,
so that lane's real sources are the vendor libraries (GameCODA 2.10, strmbase) and best-guess naming.

**Disagreements with NAMES.tsv** (`out/DISAGREE_RANKED.tsv`, 136 rows, ranked): this is the high-value review list.
- 3 `agree_descriptive` names where **two independent sources give the same PDB name**: 0x006C2710
  (`?Update@CLevelLoader@@AAEXXZ`, tracker `ProcessHoverAnimQueue`), 0x0073EA00 (`??RCAnimFilterOf2Groups@@UBE_N...`, tracker
  `Accepts`), 0x00744F90 (`?OnSetInLimbo@CTCPerceiveThing@@UAEX_N@Z`, tracker `AddCombinationBlend`);
- 41 more `agree_descriptive` with one proven-tier source: best-guess names that have a real PDB name;
- 24 `agree_pdb` with a different name from one source (7 of them alias sets, i.e. retail folds: e.g. 0x00415D70 `GetString` v
  `operator CCharString`), 39 `agree_std`, and 26 that differ only in `G` v `_W` (the known wchar_t mangling question);
- 3 where the sources disagree with each other.

## 4. How the map drives fast renaming

1. **Generate decisions, do not research them.** For an open record whose map tier is P2 / P3 (or P1 with a `v*s` / shape vote), the
   map row *is* the DECISIONS.tsv line: `address  name  basis=pdb  evidence=<sources and referrers>  lane`. `tools/map_to_decisions.py`
   (this folder's `../tools/`) writes them per owner unit and runs `decisions_check.py --pending`. No agent time goes into the name.
2. **Route by edit shape.** A name whose only change is a class / member token is a T1 token rename (`apply_tokens.py`, then
   `respell_batch.py build`). A name whose calling convention, access or signature changes is a T3 port and goes to the port queue with
   the name attached, so the porter never has to look it up.
3. **Gate reads the map as a check, not as a proof.** A cheap gate step: a kit's new self spelling for address X must not contradict
   a P2 / P3 map row for X (refuse), and a kit that renames X to a best-guess name while the map has a proven-tier name gets a warning.
   The map never replaces the object proof.
4. **Refresh loop.** Every landed kit adds seeds (new `agree_pdb` pairs), so the map is rebuilt after each census delta: 22 s for
   propagation, about 6 minutes for the exact-byte pass (run that one rarely; it adds 1,370 pairs).
5. **Next sources, in order of expected yield**
   - *Unlanded functions*: seed from `P` rows that are untracked and iterate; then mark each new pair's callees (the 3,774
     candidates need one more referrer or a shape match to be promoted).
   - *FableWin.exe / FableWin.pdb* (debug, 164,501 procs): no byte or shape match is possible, but call order survives in a debug
     build more often than not; run the same propagation with FableWin as a second donor and require the two donors to agree
     (that is the "two PDB sets" rule made mechanical). Codex's two-donor slot rule already does this for virtuals.
   - *Data*: PDB `S_GDATA32` / `S_LDATA32` records (this cut reads publics only) to name file statics.
   - *GameCODA 2.10*: add `CODAApi.lib` to `libsig/` (docs/BUILDING.md has the fetch); Codex's 49 matches are the expected result
     and its 16 relocation failures are the cases to look at.
   - *FSE manifest, EgoCore*: name-set evidence only (a second spelling source), never a placement.
   - *Ego_d carved names*: spelling evidence only (24 linked procs).

## 5. Reproduce (about 7 minutes; scratch output)
```
S=$S; cd $S/codex_review/symbol_map
export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe" EGO_R_EXE=$S/dl/debug_owner/ego_r.exe EGO_R_PDB=$S/dl/debug_owner/Ego_r.pdb
export REPO=<clean FullDecomp worktree> STARTS_GZ=<retail starts: address size kind; Codex retail_map/starts.tsv.gz was used>
python3 -I match_bytes.py out     # 326 s  exact masked bytes
python3 -I match_fuzzy.py out     #  21 s  instruction shape seeds
python3 -I match_prop.py out      #  22 s  anchored propagation + PRECISION.tsv
CODEX_MAP=<retail_map dir> CODEX_PROBE=<probe.tsv> python3 -I combine.py out     # the map, NEW_FOR_OPEN, DISAGREE_NAMES
```
Caveats: retail function extents come from Codex's `starts.tsv.gz` (the repo's partition algorithm run on its machine; data only,
not re-derived here). The leave-one-out precision uses the tracker as truth, and the tracker's own names partly came from related
evidence, so treat the percentages as estimates. `ref` votes need the referrer pair to be right: a wrong seed propagates.


## Baseline note (added last)
Of the 2,260 lane decision leads the map produces, 1,875 restate a name the tracker (`pdb_spelling` / `rtti`) or the assign file's `target_or_best` already carries; 385 are new names (CODEX 153, A 143, C 54, B 35). The map's value for the Claude lanes is the second source and the edit shape; for CODEX it is new names. The same check was not run on the 3,138 NEW_FOR_OPEN rows as a whole: expect most `rtti_identified` and `split_fixable` rows there to be already-known targets too.

## Rebuild 2026-12-21 at d1bddab846 (count-only tables in counts_d1bddab846/, log run_d1bddab846.log)
- Inputs: the census tracker NAMES.tsv of the day (not the committed 12-18 copy), the debug exes and PDBs, and a retail starts list rebuilt from rebuild/oracles/auto-re-candidates.tsv (58,911 functions). The Codex review-18 starts list and its map / probe sources were not available.
- **Gotcha:** match_fuzzy.py / confirm.py read STARTS_GZ with `l.split('\t')` and compare `p[2] == 'function'` without stripping the newline. A three-column file therefore gives 0 retail functions, and propagation, confirm and fw name nothing. Give the file a fourth column.
- Result (code): P3 820, P2 11,284, P1 24,137, CAND 2,102, OPEN 12,509 (out_7eefa5473e: 939 / 13,515 / 22,012 / 2,525 / 12,529).
  - 30 proven names changed. All 30 were old-map P1a twin-propagation errors (CCountedPointer DeleteData / ShareData, GFSerialise instances), and the tracker agrees with the new map in every case.
  - 452 newly proven, 610 lost. The losses are mostly the Codex-only sources (cdx / cdxr).
