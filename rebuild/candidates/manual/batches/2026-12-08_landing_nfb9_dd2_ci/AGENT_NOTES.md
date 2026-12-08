# NFB9 hand-back (PRIORITY nfb9, 2026-12-08)

FABLE_ROOT wt_T1B2 at 5f547b2e9a (read-only; its 26 uncommitted tier-1b manifest lines left alone). No account-B address touched: every address
below checked case-insensitively against the main checkout's UNMATCHED_ROWS.tsv (0 hits; positive control 0x00437D10 = 1 hit). No git used.
Object trees deleted after each run was recorded. Staleness rechecked at main 830ef88ad5: every orig/ file equals main and every deleted /
rewitnessed table line is still in main's reloc_bindings.tsv.

## Count: 8 runs, 17 rows, 17 ACCEPT, 0 rejected; 3 header opt-ins; 3 binders held (HELD.tsv), 4 follow-up binders (NAME_FIXES)
| run | rows | what | moves |
|---|---|---|---|
| ondiecd | 0x00668ED0 | checked_delete<CThingBodyReorienter> self; held delete of `??1CTCMapwho@@QAE@XZ 00863790` landed | 2 |
| dd2_ci | 0x00668E20, 0x00669440, 0x008631A0, 0x00662970 | DeleteData / Reset <CCreatureInteraction>, ~CCreatureInteraction, binder | 3 |
| dd2_psc | 0x00AECBF0, 0x00AECC30 | DeleteData / Reset <NParticleEngine::CPSCManager> | 3 |
| dd2_shared | 0x00A47040, 0x00A47060 | DeleteData / Reset <C3DSkeletalMorphParameter::CShared> (+ callee binding respelt to FableWin ~CShared) | 3 |
| dd2_hlb | 0x0048D890, 0x0048D8B0 | DeleteData / Reset <CHeroLogBook> (+ callee binding respelt to ~CHeroLogBook) | 3 |
| dd2_snd | 0x009A6C00, 0x009A72D0 | DeleteData / Reset <CASoundManager>, **descriptive** (no PDB; T best-evidence, see README) | 1 |
| inv581 | 0x00581D8E | coordinator extra: self QAE -> QBE (three PDBs), ported onto engine/CTCInventory.h | 1 |
| unsheathe2 | 0x008CD820, 0x008CDA30, 0x00AF1600 | binders onto `??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ` / `??1CSymbolMap@@UAE@XZ` | 0 |
Expected tracker moves: 16 (runs/EXPECTED_MOVES_ALL.tsv). Every row: RELOCATION_MATCH (or MATCH) PASS non-strict, strict PASS except where HEAD is
already strict HEADER_POLICY (dd2_ci 0x00662970, unsheathe2 x3: same at HEAD); pk_all no new NEQ; census per run; lcrest PASS for all 8 (dd2_hlb rerun after the assert pin; unsheathe2 rerun after the rewitness form).

## ICF: none. Every DeleteData / Reset / destructor of deletedata2 has one name per address in each PDB and is a call or store target of its own.

## Header opt-ins (add-only, macro off = unchanged; PPID proof in each run's evidence)
- engine/CThingBodyReorienter.h `FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL` (ondiecd; H-NFB7-1 granted).
- engine/CCreatureInteraction.h `FABLE_RETAIL_CCREATUREINTERACTION_DTOR_DECL` (dd2_ci).
- engine/CHeroLogBook.h `FABLE_RETAIL_CHEROLOGBOOK_DTOR_DECL` (dd2_hlb; its two trailing static asserts pinned with FABLE_STATIC_ASSERT_AT(37/38):
  60 includers same).

## Landing order
All 8 runs are independent: no shared row, header or reloc_bindings line. Any order. Suggested: ondiecd, dd2_ci, dd2_psc, dd2_shared, dd2_hlb,
dd2_snd, inv581 (unblocks T1B6's 0x0062A180), unsheathe2.
T3 pulls (each run's T3_PULL.tsv, exact lines; lcrest with REL=<token>):
- dd2_psc: nf311 0x00AECA80, flatten2 0x00AECBF0.
- dd2_shared: flatten2 0x00A47040.
- dd2_hlb: flatten2 0x0048D890.
- inv581: nf317 0x00581D8E (R-NFB9-1).

## reloc_bindings lines (symbol, target, witness): 11 deleted, 2 added, 1 rewitnessed
- ondiecd: delete `??1CTCMapwho@@QAE@XZ 00863790 00668ed0`.
- dd2_ci:
  - delete `?Destroy_00668e20@@YIXPAX@Z 00668e20 00669440`;
  - delete `?Reset@CInteractionPointer@@QAEXPAVCCreatureInteraction@@@Z 00669440 00662970`.
- dd2_psc:
  - delete `?CTCMapwho_Cleanup@@YIXPAVCTCMapwho@@@Z 00aeca80 00aecbf0`;
  - delete `?Destroy_00aecbf0@@YIXPAX@Z 00aecbf0 00aecc30`.
- dd2_shared:
  - delete `?CTCMapwho_inner@@YIXPAVCTCMapwho@@@Z 00a46d90 00a47040`;
  - add `??1CShared@C3DSkeletalMorphParameter@@QAE@XZ 00a46d90 00a47040`;
  - delete `?Destroy_00a47040@@YIXPAX@Z 00a47040 00a47060`.
- dd2_hlb:
  - delete `?CTCMapwho_helper@@YIXPAVCTCMapwho@@@Z 0048d7c0 0048d890`;
  - add `??1CHeroLogBook@@QAE@XZ 0048d7c0 0048d890`;
  - delete `?Destroy_0048d890@@YIXPAX@Z 0048d890 0048d8b0`.
- dd2_snd: delete `?Destroy_009a6c00@@YIXPAX@Z 009a6c00 009a72d0`.
- inv581: none.
- unsheathe2:
  - delete `??1CCreatureAction_UnsheatheItemFromInventory@@QAE@XZ 005cc091 008cd820`;
  - rewitness `??1CSymbolMap@@QAE@XZ 006fd040 00af1600 -> 006f9be0` (land_check's `rewitness` action; four other binders still call the
    QAE spelling).

Witness-derived leaf adds (land_check's witness stage) are in each run's evidence/WITNESS_HAND_TABLE_CHANGES.tsv for the coordinator, not in TABLE_CHANGES.

## Held / not done (HELD.tsv: the first three; NAME_FIXES.tsv: the four CSymbolMap binders)
- Binder 0x0048A1A0 (Reset<CHeroLogBook>): it needs CHeroLogBook's inline STLport constructor.
- Binder 0x009A6610 (Reset<CASoundManager> + the CSoundManagerLH ctor): engine/CSoundManagerLH.h is abstract and has no ctor declaration.
- Binder 0x006DF970: T3 route4-identity.
- The four CSymbolMap QAE binders 0x006F9BE0 / 0x006FD330 / 0x006FD400 / 0x00AF2160.
- Item 4 (H-NFB3-2 0x007713C0, the GetDef candidates 0x007719C0 / 0x0056D0C0 / 0x00771510): not started (context).

## Debt found (DEBT.tsv): D-NFB9-1 (0x00AEBE20 DeleteData copy NEQ at HEAD), D-NFB9-2 (0x00A454F0 / 0x00A455A0 copies NEQ at HEAD); both unchanged.
