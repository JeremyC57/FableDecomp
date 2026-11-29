# NF503 item 1: the 33 stand-in atexit thunks as `_$E2` selves (R502-7 (b))

Status: **pilot 3 -> 2 pass (the template shape held on `.drectve`); script over the other 30 -> 4 generated, 3 pass. Ready to land:
`batches/t1/` (2 units, 4 rows) and `batches/t2/` (3 units, 6 rows).** Tracker (current tree): **thunk closes 3, initializer closes 3 (through the 5 new einit_thunks lines
only), datum closes 3; 0 other moves, 0 new splits.**

## What the landed `_$E2` rows look like (58 rows with `// Leaf: _$E2` by my count; the brief says 65, presumably counted another way, e.g. tracker selves)
- Each one defines the datum in its own text: a class static (`CCountedPointer<CStartupDefinitionManager> CStartupDefinitionManager::PClass;`),
  a namespace or anonymous-namespace global (`namespace { CTexture GFontTextureCache; }`), or a template static (the template definition
  plus an explicit instantiation, 0x01229400). VC7.1 then emits `_$E1` (the dynamic initializer) and `_$E2` (the atexit destructor), and
  the row grades `_$E2`.
- The object therefore defines the datum. Where the initializer row is also landed in that form (0x0121A2DC / 0x01228AF1,
  0x0121E030 / 0x01229280), **both objects define the same non-static datum**. Those rows carry the comment "the pair's known LNK2005".
  That is the brief's condition, so these units use Option S: the owner is the initializer, which defines the datum once, and the thunk
  is a thin row (the R499-6 vtunit form).

## The unit (tools/thunk503.py: prep / grade / analyze; no hand edits)
- **Owner = the initializer row.** Its stand-in `struct CStatic_<t> { ~CStatic_<t>(); }; CStatic_<t> g_CStatic_<t>_<t>;` is replaced by
  the real datum's definition. The code comes from the datum symbol:
  - shape `cls`: the class's shared header plus `CCountedPointer<T> C::M;`. Each `#ifdef FABLE_RETAIL_*` around the header's declaration
    is defined first (the existing opt-in, R490-1).
  - shape `ns`: a namespace global, with T forward-declared in its namespace.
  - shape `tpl`: a template static.
  
  The owner also gets `// Leaf: _$E1` and an `Option S owner` note.
- **Thin = the thunk row:** comments, `// Leaf: _$E2`, `Option S`, and `#include "../src/compiled/<owner Source>"`. Tests are unchanged:
  they are standalone (NF284 D2), and vland links a self-contained test first.
- **The datum name** is the tracker's PDB spelling at the address the retail thunk names (an absolute operand in its body), never the
  anchor's X. The anchor disagrees on OPEN rows: for 0x0122A740 it says CMovieSubtitles::PFont, but the datum 0x013CA818 is
  `CTBaseSingleton<CFileInstaller>::PClass`, agree_pdb, and Ego_r puts that pair in lib_file_installer.obj.
- **Per unit, the hand-back carries:**
  - SELF_SYMBOLS: `_$E1` / `_$E2`;
  - TABLE_CHANGES: a delete of the stand-in datum line the thunk witnessed;
  - DATUM_WITNESSES.tsv: a sidecar line for the thin row (R501-1, hash of the thin file);
  - EINIT_THUNKS.tsv: an einit_thunks line for the owner (R502-5, hash of the new owner file);
  - CATALOG.tsv: a relabel to the PDB proc names (RHP6-7).

## Gates (batches/<b>/evidence/thunk_gates.tsv, census.txt, su_*.out, trkcmp_*)
| Gate | t1 (2 units) | t2 (3 units) |
|---|---|---|
| vland HEAD = new: owner RELOCATION_MATCH PASS both sides, and also under LANDVERIFY_STRICT_LEAF=1 | PASS | PASS |
| thin row: HEAD RELOCATION_MATCH -> NEW RELOCATION_MATCH PASS under LANDVERIFY_STRICT_LEAF=1, Leaf `_$E2`, no new warning | PASS | PASS |
| r449d strict HEAD v NEW (owner and thin) | RELOCATION_MATCH both | RELOCATION_MATCH both |
| exactly one `_$E1` / `_$E2` pair in the NEW object, read from the object; `_$E1`'s relocations are `_$E2`, `_atexit` | PASS | PASS |
| objgate (departure, recorded): `_$E1` bytes and relocation offsets / types equal HEAD v NEW (full ALL_EQ cannot hold, because the DEF set and `_$E2` change by design) | PASS | PASS |
| `.drectve` equal | PASS | PASS |
| DEF datum symbol = the tracker PDB spelling (access letter included); symbols gained / lost listed | PASS | PASS |
| name_gate like for like (R499-3b): every symbol gained is in a PDB set | PASS | PASS |
| absolute callee / datum check, `reloc_identity.check` on each thin object's `_$E2` with its built bytes (evidence/reloc_identity_thin.txt): 0 hard errors; pairs = (the datum's PDB spelling, the datum BASE address) and (`??3@YAXPAX@Z`, 0x00BFE9BC, its agree_pdb self). The gate in thunk503 analyze reads the addend, so it also sees datum+4 | PASS | PASS |
| /FORCE link: HEAD {owner, thin} 0 duplicates; NEW (one object per TU) 0 duplicates, 0 unresolved; planted control (owner + thin = one TU twice) flags 1 duplicate | PASS | PASS |
| `??_7` / `??_G` / `??_E` definers HEAD v NEW: none both sides; a planted `??_7CPlanted@@6B@` flags | PASS | PASS |
| old-spelling census (RHP6-2 text census + table witnesses, not a compile: every old self / static / struct / `g_pointer_<addr>` is a made-up name, and a whole-word grep of every landed source and test outside the unit, plus reloc_bindings.tsv, finds 0 hits, so no compile was owed) | 0 hits | 0 hits |
| new-name census: no other landed source defines the datum | none | none |
| pk (RHP5-9): pick-any COMDATs the owner gains (`??0` / `??1` of `CCountedPointer<T>` from the shared header) are no tracker address's self | none claimed | none claimed |
| s_unit_check `--objdir` (repo tool, unchanged): OK; planted control (thin Leaf `_$E9`) FAILs "leaf not defined" | OK / flags | OK / flags |
| clang precheck: HEAD row, NEW row (sandbox include tree), landed test, in an earlier call | 6 / 6 PASS | 9 / 9 PASS (after 1 regeneration, below) |
| T3 / reserved / claims / locks screen (all 66 addresses) | clear | clear |
| tracker dry run on the current tree (A base v B overlay; Bn without the einit lines; Bp planted), back to back | below | below |

**s_unit_check needs no patch.** `defs()` already accepts storage class 3 (static) and the leaf test accepts `_$E<n>`, so the SAL_ROUND DEF
change is already in the working tree. The planted control (a thin Leaf `_$E9` that the unit object does not define) fails as it
should (`su_t1_plant.out`, `su_t2_plant.out`). So `tracker/` has no s_unit_check patch; the control is the evidence.

## Tracker (tracker/compare/; rerun after the coordinator's 2026-11-29 note on the moved tree, whose tracker carries the anchor + chain rules
with the landed 2-line einit_thunks.tsv; base and overlays back to back with the same tracker file)
- `trkcmp_t12.txt` compares base A against B (t1 + t2 rows, SELF_SYMBOLS, TABLE_CHANGES, DATUM_WITNESSES, and the 5 EINIT_THUNKS lines
  added to the landed 2). Counted apart, nothing else moves and there are 0 new splits:
  - **thunk closes: 3** (0x01228BB0, 0x0122ABB0, 0x0122ABF0; standin -> agree_std);
  - **initializer closes: 3** (0x0121A3A0, 0x012244C0, 0x012244D0; standin -> agree_std, through the new einit_thunks lines only);
  - **datum closes: 3** (0x013B8998, 0x013D2E1C, 0x013D2E24; split_fixable -> agree_pdb).
- `trkcmp_t12_noeinit.txt` (B without the 5 lines): the 3 thunks and 3 datums close and no initializer does, so a thunk close alone does
  not close its initializer.
- `trkcmp_t12_plant.txt` (control: 0x0121A3A0's line with a wrong hash): 0x0121A3A0 stays open, the rest close.
- Earlier, on the pre-note tree: `trkcmp_t12_chain_plant.txt`, a wrong-hash **sidecar** line for 0x01228BB0, kept the thunk and its
  initializer open.
- **EINIT_EVIDENCE.tsv** (per batch, `tools/einitev503.py`) has the re-derivation for each proposed einit_thunks line:
  - the compiled NEW `_$E1` is exactly `push offset _$E2 ; call _atexit ; pop ecx ; ret` (12 B; opcodes checked; relocations `_$E2`
    dir32 +1 and `_atexit` REL32 +6, nothing else);
  - the retail relocation names that thunk address (vland `RELOC_NAME` / `RELOC_CONFLICT: _$E2 -> <thunk>`, and the retail push operand);
  - row_sha1 = the sha1 of the raw bytes of the owner file that lands.
  
  All 5 lines are OK. The two non-closing units' lines (0x01224080, 0x012244B0) move nothing until their thunk closes.
- The other two units convert without closing, because their datum keeps another stand-in binder (follow-up F503-1):
  - 0x01224080 / 0x0122A700: datum CMovieSubtitles::PFont, binder 0x009BD910 `g_pSubtitleFont`;
  - 0x012244B0 / 0x0122AB70: datum PEmitterDatabase, binder 0x00AEB850 `g_ParticleEmitterDatabase`.
- Strict-debt pk test (coordinator note 3): no thunk unit is strict HEADER_POLICY (all RELOCATION_MATCH both sides), and no unit emits a
  NEQ copy of a claimed self.

## Pilot and scale
- Pilot (one of each shape; `evidence/t1_pilot3*`):
  - 0x01228BB0 `cls` (CProgressDisplay::PFont): PASS.
  - 0x0122ABB0 `ns` (NParticleEngine::PEmitterManager): PASS.
  - 0x0122A740 `tpl` (CTBaseSingleton<CFileInstaller>::PClass): every gate passes except two:
    - `.drectve`: the explicit instantiation adds `/include:<datum>`;
    - the planted link control does not flag, because the template static is a pick-any COMDAT.
    
    This is held for ruling R503-2. The landed 0x01229400 has the same form.
  - Rate 2 / 3.
- Script (`work/spec_t2.tsv`, the 30 others): 4 generated. The first t2 grade passed all 4 (`evidence/t2_first/`), but the pk check then
  found 0x012244E0's owner emitting a NEQ pick-any copy: `??1?$CCountedPointer@VCAEnvironmentInteraction@NParticleEngine@@@@QAE@XZ`,
  53 bytes against retail 44 at its self 0x004191C1 (agree_pdb). That unit was held (RHP5-9 / R491-6), and t2 was regenerated with 3
  units and regraded: all gates pass.
- The first t2 prep failed clang on 0x01224080: CMovieSubtitles::PFont is declared under `#ifdef FABLE_RETAIL_CMOVIESUBTITLES_GETCHARWIDTHW`.
  The generator now defines the enclosing FABLE_RETAIL_* opt-ins; this was a generator fix, not a hand edit.

## Holds (28 of the 33; batches/t2/SCREEN.tsv plus the two above)
| Reason | Thunks | Route |
|---|---:|---|
| DATUM_NO_PDB_SPELLING: the datum address has no PDB spelling (split_unknown 10, standin 2, agree_descriptive 2, agree_unverified 2, and the 1-byte empty thunk 0x01228A50 with no datum) | 17 | identity research per datum (no names invented) |
| DATUM agree_std: STLport vector datums (0x01229AB0, 0x0122AA80, 0x0122AAB0) | 3 | R501-6 keeps them open even when converted; the 17-byte vector-destructor shape is not generated |
| TPL_DRECTVE_INCLUDE: CTBaseSingleton / NoDefaultAlloc PClass (0x0122A740 pilot, 0x01228B30, 0x01229190, 0x0122A830, 0x0122A900, 0x0122A960) | 6 | ruling R503-2 |
| CLS_MEMBER_NOT_IN_HEADER (0x012288D0 CUserProfileManager::PClass) | 1 | header lane (HP8): engine/CUserProfileManager.h does not declare PClass |
| PK_NEQ (0x0122AC30 PEnvironmentInteraction: NEQ `??1` copy at 0x004191C1) | 1 | port the CCountedPointer destructor variant first (R491-6) |

Total: 33 = 5 landable + 17 + 3 + 6 + 1 + 1.

Each pair's Ego_r object is in the owner comment. The four NParticleEngine pairs are all in one Ego_r object (particle_engine.obj, procs
68-75). Retail places their four initializers and four thunks consecutively, so they are one retail TU. NF503 grades each pair as its own
unit; the 8-member unit is ruling R503-3.
