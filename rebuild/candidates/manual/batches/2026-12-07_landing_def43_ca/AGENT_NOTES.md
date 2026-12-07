# Agent DEF43 (2026-12-07): the def lane after DEF42 (worktree wt_DEF43)

## Status
Four runs in `runs/`, land_scripted format, 8 rows, all full ports (strict headers + strict leaf, RELOCATION_MATCH PASS). Stock `land_check pre`
on each stops only at the coordinator's DEF43 claim line; `lcrest` gives the rest of pre. cb, cd and cw are also held by T3 lines that they
retire; their PASS comes from `lcrest` with `REL=` (release simulation), conditional on the pull / re-key.

| run | rows | what | state |
|---|---|---|---|
| ca | 4 | the `??1CItemVector` callee chain bottom up: 0x005C2996 push_back, 0x005BF9B5 CCategory::GetAllInventoryItemsOfTypeInCategory, 0x005BFA69 GetAllInventoryItemsOfType (IBE), 0x005BFC90 GetBestFishWeight; one header opt-in (CCategory.h) | READY; no T3 line; lcrest PASS |
| cb | 1 | 0x005BFAC6 ConfiscateAllItemsOfType (nf303's key) | READY with the nf303 re-key (T3_REKEY_OLD/NEW, key 0x005C00A0) + HAND rewitness to 005c00a0; lcrest REL=nf303 PASS |
| cd | 2 | 0x005C1F1F vector<CItem>::_M_clear, 0x005C18C6 __destroy_aux<CItem*> (DEF41 NAME_FIXES; nf409) | READY with T3_PULL nf409 (one line); lcrest REL=nf409 PASS |
| cw | 1 | 0x005C99BE CTCInventoryWeapons::GetTimeWieldedWeapon (an emitter; access2 / nf317 / nf321) | READY with T3_PULL x3; lcrest REL=access2,nf317,nf321 PASS |

## Landing order
1. **ca** (copy `HEADERS/engine/CCategory.h`; 3 deletes + 4 adds; relabel, no header line).
2. **cb**, after ca: replace T3 line 851 (`runs/cb/T3_REKEY_OLD.tsv`) with `runs/cb/T3_REKEY_NEW.tsv` (key 0x005C00A0, R43-1); then pre;
   then TABLE_CHANGES (1 delete), HAND_TABLE_CHANGES (rewitness `??1CItemVector@@QAE@XZ` 005bfac6 -> 005c00a0), relabel. Never before ca: its
   call binds ca's table add and its delete needs 0x005BFC90 ported.
3. **cd** (independent of ca / cb / cw): pull `runs/cd/T3_PULL.tsv` (nf409's 0x005C18C6 line) by exact content before pre; 1 delete; relabel.
4. **cw**, after ca (independent of cb / cd): pull `runs/cw/T3_PULL.tsv` (3 lines, by exact content) before pre; 1 delete. No relabel
   (label already right). Alone (before ca) it would move 0x005BFA69 to standin.

T3 lines are given verbatim and each is present exactly once in the repo's T3_PORT_QUEUE.tsv (checked with `grep -cxF`); the repo file is one
line shorter than the worktree's after 851, so pull by content. No proposed T3 line writes a 0x address except its key.

## Moves
`runs/EXPECTED_MOVES_ALL.tsv`: 8 net moves; `trkrun ca cb cd cw` gives exactly these (`runs/TRACKER_MOVES_ALL.txt`). Per run: ca 5, cb 1 (after
ca), cd 1, cw 2 (after ca). agree_pdb +4 net (0x005BF9B5, 0x005BFA69, 0x005C08E6, 0x005C99BE), agree_std +1 (0x005C18C6), split_fixable
+3 (0x005BFAC6, 0x005BFC90, 0x005C2996: callers outside the runs still bind made-up spellings; NAME_FIXES).

## Recipe / findings
- **push_back<NInventory::CItem> (0x005C2996)** is the 0x0049417D form (fable_containers.h vector, explicit instantiation of push_back, /Os) but
  needs `FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY`. Without it the TU instantiates the out-of-line `_M_insert_overflow` body. That pulls
  `_M_clear` and `??_GCItem` with it, and all three read NEQ at their table addresses (187 v 176, 30 v 35, 28 v 31). Those would be new NEQs
  against a stand-in HEAD object that defines none. With it: 1 EQ / 2 NOADDR, leaf unchanged.
- **The callers of push_back** need `FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE` (declaration only: retail calls the COMDAT).
- **The ??1CItemVector emitters** (0x005BFAC6 / 0x005BFC90 / 0x005C99BE) are the 0x005BFA8E recipe as DEF40-42 said: complete methods PASS22 +
  CONFISCATED + ALL_ITEMS_CHAIN_PASS22 and `template<> vector<NInventory::CItem>::~vector();`. PERITEMDATA where the per-item data is read.
  The inline STLport vector constructor gives both of retail's zeroing forms (`xor eax,eax` + movs in 0x005BFAC6, `and [..],0` in 0x005BFC90,
  the result register in 0x005C99BE) with no source difference. Each matched on the first compile.
- **CTCInventoryWeapons.h** declares GetTimeWieldedWeapon under `FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS`. The same declaration also sits under
  the unrelated `..._CDRAWABILITYBUTTONS_TEST_CTORS_PASS27` block; that macro does not declare it for a CTCInventoryWeapons member TU.
- **__destroy_aux<CItem*> (0x005C18C6)** needs CItem's destructor implicit (TRANSFERIN, as the 0x005C1390 `??_GCItem` row). VC7.1 compiles
  `p->~CItem()` to retail's `push 0 ; call ??_GCItem` only then. See FLAGS F43-1: under plain CONFISCATED (out-of-line `~CItem();`) a TU that
  instantiates `_Destroy` on CItem emits a `??_GCItem` copy that reads NEQ at 0x005C1390 (a recipe note; every landed carrier is already identical).
- **0x005BF77D does not reference `??1CItemVector@@QAE@XZ`.** It defines a same-named inline copy: its local CItemVector is really
  vector<pair<long,long> >, per nf307. After ca / cb / cw, only 0x005C00A0 references that binder.

## Header-set check
- **engine/CCategory.h** (ca; the def lane's: BRIEF_BEH6 / BEH7 name CCategory.h and CTCInventory* as DEF headers; not in BRIEF_BEH50's set,
  no BRIEF_BEH51 exists). The change is add-only: `FABLE_RETAIL_CCATEGORY_ITEMSOFTYPE`, one public const declaration, before the class end.
  - The pinned `FABLE_STATIC_ASSERT_AT(67, ...)` is unaffected.
  - hdrcheck2: `default=same` plus `=same` for all 25 existing macros (`runs/ca/evidence/HDRCHECK2.txt`).
  - Includer compare: 582 / 582 same, 0 DIFF (every landed source / test including CCategory.h directly or through its 12 includer headers).
- No other header changed. CTCInventoryWeapons.h, NInventory_CTCInventoryBase.h and fable_containers.h are used as they stand.
- ppcheck: every row preprocesses the same against the worktree's and the repo's rebuild/include.

## Strict-grade warnings
ca / cb / cw: none. cd: two WARN RELOC_NAME (label text only; runs/cd/README.md).

## Narrow ports
None. All 8 rows pass strict headers. HEAD failed strict on 7 of them: LEAF_MISMATCH on the stand-in selves, HEADER_POLICY on 0x005C99BE.
The eighth, 0x005C18C6, already passed strict at HEAD.

## Census (R41-1)
- **ca:** push_back<CItem> is the only new self that can be a pick-any copy. 204 rows compiled (DEF42's 1,703-row CItem list, narrowed to
  sources naming push_back / back_inserter / PushBack), plus 6 current-tree rows naming push_back and an inventory header that the list
  lacked: 0 carriers, 0 CLFAIL.
- **cd:** 318 rows compiled (the CItem list narrowed to CItem / CONFISCATED / CCategory / ALL_ITEMS_CHAIN / PERITEMDATA).
  - Carriers of `__destroy_aux<CItem*>`: 0x005BF91A, 0x005BF969, 0x005C1ECC. Carriers of `??_GCItem`: the same three plus 0x005C1390.
  - All are symeq-identical to cd's copies. No carrier of `_M_clear<CItem>`.
  - Both cd spellings were already table-bound at these addresses, so no object's pk mapping changes.
- **The other selves** (0x005BF9B5, 0x005BFA69, 0x005BFAC6, 0x005BFC90, 0x005C99BE) are out-of-line members, defined only in their own rows.
- **pk_all new v HEAD:** no NEQ in any new object, so no R42-2 case.

## Table witnesses
- `WITNESS.txt` (ca / cb): every post-landing table line witnessed by a run row is a symbol of its new object. The one exception is
  `??1CItemVector@@QAE@XZ` (005bfac6), which cb's HAND line rewitnesses.
- REWITNESS.txt (cb): the HEAD objects of 0x005C99BE and 0x005C00A0 reference `??1CItemVector@@QAE@XZ` (U); cw ports 0x005C99BE, so cb rewitnesses
  straight to 0x005C00A0. 0x005BF77D defines a same-named copy (T).
- cd adds no table line. Its `??_GCItem` call resolves to the object's own pick-any copy.

## Scope not done (HELD.tsv)
- 0x005C00A0 (~CTCInventoryBase) and 0x005BF77D: the last nf303 items.
- 0x005C2013 / 0x005C140E / 0x005C10CC / 0x005C1474 / 0x005C132C: mapped, with blockers noted.
- 0x005F3DC6 (DEF41 NAME_FIXES).
- F42-1 / F42-2 (not attempted).
- Scope 3.

## Process disclosures
- **git:** none. The DEF42 no-op shim was on PATH only inside trkrun.sh (trk.py / naming_status). land_check pre and lcrest ran without it.
- **Writes:** only under $A. Probe compiles used absolute paths; no stray directory was made in the worktree (checked).
- **LANDING_IN_PROGRESS polling:** every grade (grade_run2.sh), cl compile (cl1.sh), gates.sh (pk_all + relsym), hdrcheck2, the census (per
  row), land_check / lcrest and the direct pk_all of the push_back probe waited on the flag.
  - One wait happened: BEH50's landing at 13:17. My first probe compile was blocked behind it until its `timeout 400` killed it.
  - Not polled, read-only: clang -fsyntax-only / -E (ppcheck, the includer compare), symeq, llvm-nm, objdump, and the relsym rerun against the
    post-landing table.
- **Processes:** no pkill. Every background job (grades, census x2, includer compare, trackers, land_check) was waited on to completion.
- **T3_PORT_QUEUE:** the repo's copy is one line shorter than the worktree's after line 851, so every T3 file is given by content.
