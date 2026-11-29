# NF499 pilot (2026-11-29): the split_fixable generator on stream E `member_rename`

Snapshot: the working tree after cf8690bbec / c5119cfc9a (tracker `tools/ns499.py` = naming_status.py with git stubbed; totals
equal NF498's 453dafb731 counts except the R498 rule moves). Generator: `tools/gen499.py` (docstring has the phases).

## 1. What the 1,244 really are (pre-screen, no compiles, all 1,244)
`tools/prescreen499.py` -> `work/pre_E/PRESCREEN.tsv`; `tools/subshape499.py` -> `work/pre_E/SUBSHAPE.tsv`.

| Pre-screen verdict | Targets | What it is |
|---|---:|---|
| shape | 546 | not an in-place member rename (below) |
| family | 226 | a retype position with no ruled route: ref / ptr other class -> PDB class 99 + 4 stand-in (R491-4), ptr->ref other type 49, enum 39, val->ref 8, by-value class 6, ... |
| identity | 110 | the PDB sets hold 2-6 overloads of the target's Class::Method (109: a binder's overload choice is not a name source, R497-1) or the old self is itself a PDB name |
| two_edit | 18 | a retype that also changes access / virtual (two routes on one row) |
| header | 10 | a shared header line declares the member with the old type (R491-1; HP4's lane) |
| thin | 7 | the self's file is #included by another landed file (Option S / fold) |
| stay_off | 3 | HP4 stay-off rows |
| **READY** | **324** | routes: flatten 211 (124 of them the `X_Alloc` factory family), sr491 73, access 40 |

The 546 `shape` holds (sub-shape): special names / C / compiler symbols 130, scope missing (namespace or outer class) 91, template
instance spelled as a plain name (`X_float` -> `X<float>`) 84, another member name in the same scope 58, **a self named for another
class entirely (screen miss: class move / identity conflict) 55**, `...Methods` stand-in alias of the class 53, unparsed (mostly free
functions named for other classes) 53, flatten under another member name 19, extra scope 3.

**So NF498's 1,244 "member renames inside the right class" are 324 by this pre-screen, and 106 at the generator stage (section 4).**

## 2. Pilot selection
`tools/pick499.py work/pre_E/PRESCREEN.tsv 50 499`: seeded, one target per class, quota per shape proportional to the 1,244 (holds
included): retype 17, other 14, flatten 9, rename 6, access 2, c_symbol 1, compiler 1. 16 of the 50 were pre-screen READY.

## 3. Runs
- **Run 1** (routes access / sr491 / flatten): **0 rows reached the gates.** Biggest gen-stage reason: 6 of the 9 flatten targets are
  the `X_Alloc` factory family, whose PDB symbol is a STATIC member (`?Alloc@X@@SIPAVCTCBase@@AAVCThing@@@Z`), which flatten_pilot
  declines ("not a plain member function").
- **The fix:** route `alloc` (`tools/alloc499.py`): `X* __fastcall X_Alloc(P* owner)` -> `static CTCBase* __fastcall X::Alloc(CThing&
  owner)`, the parameter's uses become `((P*)&owner)` so the constructor call keeps its HEAD binding, the result is cast to CTCBase*
  (retail returns the block unadjusted). Identity per row: the symbol in BOTH PDB sets, ONE `?Alloc@X@@` symbol, and the constructor the
  body calls (address from the row) reads agree_pdb as `??0X@@` (added after the advisor review; the 4 pilot rows pass it).
- **Run 2 (the one rerun): 4 ACCEPT of 50** (`batches/p1/`), 1 gate hold (`batches/p1_hold/`).

### Pass rate, run 2
| Denominator | Pass |
|---|---:|
| all 50 pilot targets | **4 (8%)** |
| the 16 pre-screen READY | 4 (25%) |
| the 5 rows that reached the gates | 4 (80%) |

### Per gate (the 5 gated rows)
| Gate | Pass | Note |
|---|---:|---|
| vland HEAD = new (MATCH / RELOCATION_MATCH + test PASS) | 5/5 | |
| r449d strict (`LANDVERIFY_STRICT_HEADERS=1`) HEAD v new | 5/5 | 2 HEADER_POLICY -> HEADER_POLICY, 3 PASS -> PASS (`class CTCBase;` flips nothing) |
| objgate ALL_EQ (`.drectve` equal) | 5/5 | |
| name_gate no worse | 4/5 | 0x00BDC040 (flatten): 1 -> 2 FAIL (LOCAL_CLASS CEngineLandscapeMap / ISurface). NB not like-for-like: HEAD stops at LEAF_MISMATCH, so HEAD's local models were never counted (R489-2: hold; ruling R499-3) |
| compiled census of the old spelling (sources + table witnesses), unit rows left out | 5/5 NONE | |
| new-name census | 5/5 | every new name UND only (0x004EE23F RegisterTCs, 0x00B676A0); no DEF elsewhere, no includer |
| pk / link (/FORCE) / R491-6 copies | 5/5 | pk copies 0; duplicates 0 -> 0, new unresolved 0 |
| tracker dry run | 4/4 | split_fixable -> agree_pdb x4, 0 new splits (`batches/p1/evidence/track_dry.txt`) |
| PDB set (graded symbol character-for-character) | 4/4 | all four in Ego_r AND FableWin |
| T3 lines naming a target | 0 | none (pre-screen) |

### Failure reasons, all 50 (run 2)
| Stage | Reason | n |
|---|---|---:|
| pre-screen | shape: not a member rename (other 14, rename 6, C / compiler 2) | 22 |
| pre-screen | family: class-type / enum / by-value / ptr->val retype positions | 9 |
| pre-screen | identity: several PDB overloads | 3 |
| gen | alloc: the class is in a namespace (its constructor binding would move) | 2 |
| gen | access: not an access_fix edit (fastcall member -> thiscall `QAI` -> `QAE`; one-set name with a declaration it cannot place) | 2 |
| gen | sr491: `operator()` (hdrdecl UNKNOWN_SPECIAL) | 3 |
| gen | sr491: pick491 dropped (no self_symbols line) | 1 |
| gen | sr491: generated row fails clang (const pointer into a non-const stand-in callee: R489-3 revision hold) | 1 |
| gen | flatten: header lacks the member (add-only opt-in, HP4) | 1 |
| gen | flatten: the row's test calls the old free function | 1 |
| gates | name_gate WORSE (flatten local model) | 1 |
| **ACCEPT** | | **4** |

## 4. Projection for the 1,244 (gen stage measured without compiles, `gen499.py gen proj --no-census`)
Of the 324 pre-screen READY: **106 generate** (alloc 88 -> **73 after the identity check**, flatten 16, sr491 2). The gen-stage holds:
access not an access_fix shape 34 (dtors `??1` 8, operators, convention `QAI`/`SA`->`SI`, class-type returns) + 5 declaration form;
alloc namespaced 29, constructor not agree_pdb 18, other 5; sr491 `operator()` 21, pick dropped 18, header UNKNOWN_CAP 13, locator
declined 11, T3 6, clang 4; flatten nested scope 8, static non-Alloc 9, test calls the old name 7, precheck 5, params 2, overloads 2.

| Bucket | Targets | Expected to land |
|---|---:|---|
| alloc, identity proven | 73 | ~all (the pilot 4/4; b2 measures the rest) |
| flatten, gen-ready | 16 | **~0 until R499-3**: the pilot's flatten row failed name_gate on its local model, and the flatten rows are the same shape |
| sr491, gen-ready | 2 | measured in b2 |
| gen-stage holds | 218 | 0 without generator work (FOLLOWUPS: namespaced alloc 29, access convention / specials 34, `operator()` 21) |
| pre-screen holds | 920 | 0 by this generator: identity / class moves / T3 family lines / rulings |

**Projection: about 75 of the 1,244 (6%) land through this generator as it stands; about 90 if R499-3 accepts the flatten local
models.** The pool-level rate is far under 60%, so pool-level scaling stopped after the rerun. b2 is drawn from the 106 gen-ready
targets only ("generator-ready subset"), to measure the census and gate stages there; see section 5.

## 5. Batches
- `batches/p1/` (pilot, 4 ACCEPT): 0x004D5C47, 0x004D9723, 0x004DAF85, 0x004E746D (`X_Alloc` -> `X::Alloc`). Hold: 0x00BDC040.
- `batches/b2/` (generator-ready subset, 50 targets, one per class): **27 ACCEPT** (alloc). 3 flatten rows passed every gate but are
  HOLD: their identity rests on flatten499's `--id-basis pdb2`, not on flatten_pilot's ruled RTTI guard (R499-3a).
  - gen stage: 7 alloc held by the identity check (constructor agree_unverified 6, split_fixable 1); 43 rows reached the gates.
  - per gate (43 rows, `batches/b2/evidence/GATES.tsv`): vland HEAD = new 42/43 (one flatten row DIFFER 45v41); r449d strict 43/43
    (HEAD = new); objgate 40/43 (the DIFFER flatten row; 2 sr491 rows whose generated file was the TEST text: a gen499 bug, fixed since,
    the test pass now runs apart); name_gate 36/43 (7 flatten WORSE: SHARED_HEADER_AVAILABLE / LOCAL_CLASS); old-spelling census 43/43;
    new-spelling census 38/43 (3 alloc TOO_MANY: their engine headers declare `Alloc`, so the R487-2 waiver makes 4,772 sources
    candidates; 0x00A02710's new-spelling line has rows under HP locks not compiled; 2 sr491 rows carry NF491's known conflicts);
    pk 41/43 (the 2 sr491); /FORCE link on the survivors: duplicates 0 -> 0, new unresolved 0, PASS.
- `batches/b3/` (the rest of the generator-ready targets, 50, recomputed at the tree after HP4's 59f8278a09 / e0ddd811d2): **32 ACCEPT**
  (alloc). gen: 8 alloc held by identity (constructor agree_unverified 7, split_fixable 1); 42 gated: vland / strict / objgate / link
  42/42, name_gate 39/42 (the 3 flatten WORSE), new-spelling census 35/42 (7 alloc TOO_MANY, as in b2).
- `batches/t1/` (T1 access binders, NOTES.md): **9 ACCEPT**, 9 `replace` table lines.
- **Alloc call targets checked against retail** (`batches/<b>/evidence/alloc_xr.tsv`, `tools/allocxr499.py`, no compile): in all 63 accepted
  alloc objects the constructor call's retail target is the address whose tracker self is agree_pdb `??0X@@...` and the relocation names
  that constructor. RELOCATION_MATCH alone masks that target; this is the check R499-2 rests on.
- **Tracker dry run on a fresh baseline** (after HP4's landing; `batches/*/evidence/track_dry.txt`): p1 + b2 + t1 + b3 move exactly the
  72 ACCEPT targets split_fixable -> agree_pdb, nothing else moves, 0 new splits, every table line applied (misses 0).

## 6. Measured yield (replaces the projection: p1 + b2 + b3 cover 105 of the 106 generator-ready targets)
| Stage | Targets |
|---|---:|
| stream E member_rename (NF498) | 1,244 |
| pre-screen READY | 324 |
| generator-ready (gen stage) | 106 (alloc 88, flatten 16, sr491 2) |
| alloc identity proven at gen | 73 |
| **ACCEPT, every gate** | **63 alloc** (p1 4 + b2 27 + b3 32) |
| gate-clean, held for a ruling | 3 flatten (R499-3a) |
| held at the gates | 10 alloc new-spelling census TOO_MANY (F499-11); 10 flatten name_gate / DIFFER / locked census; 2 sr491 |

**63 of 1,244 (5%)** land through this generator; the other alloc rows need F499-11 (10), their constructor's identity (16) or a
namespaced-class route (29). Gate stage on generator-ready rows: 66 of 90 gated pass (73%); alloc 63 of 73 gated (86%).
