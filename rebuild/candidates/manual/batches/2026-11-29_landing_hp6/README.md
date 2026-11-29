# HP6 landing (2026-11-29): the CSurface guard, the made-up-class generator, the CSurface duplicates

The hand-back is in `pending/2026-11-29_hp6_handback/` (NOTES.md, PILOT.md, VERDICTS.tsv, RULINGS_NEEDED.tsv, evidence/). The rulings
are RHP6-1..7 in BRIEF_NF_BATCH.md.

## Landed (land_scripted, 18 rows; 0 held)
| Unit | Batch | Rows | Change |
|---|---|---|---|
| (header) | | | `engine/CSurface.h`: an `#error` when `FABLE_RETAIL_CSURFACE_LOCK_BODY` is defined without `FABLE_RETAIL_C2DEXTENTSI_INITIALISE`. Without it, a later includer would silently get a 135 B copy |
| csurface_dups | `2026-11-29_landing_hp6_csurface_dups` | 0x009F36E0, 0x009F40A0 | 0x009F36E0 is ported onto LOCK_BODY, and its self is respelled to `?CopyFromUnsignedDataToSignedSurface@CSurface@@AAEXPBXABVCPixelFormat@@J@Z` (both PDB sets). 0x009F40A0's GetPixelFormat becomes a plain inline (RHP6-3): its copy is EQ at 0x009F2F60, which clears the duplicate |
| cscriptthing_talkedto | `2026-11-29_landing_hp6_cscriptthing_talkedto` | 0x004AABD0 | Pick-any self (RHP5-9); its one census copy is EQ |
| madeup_gen | `2026-11-29_landing_hp6_madeup_gen` | 15 rows (5 CGameScriptInterface, 10 others) | Written by HP6's generator with no hand edits: the self moves from a made-up class onto the real class in its shared header |

## Gates
**HP6's:**
- Leaves raw-equal; strict never worse.
- No `??_7` definer changes; R499-2 callee check: 28 pairs equal.
- Whole-set link: 5 -> 1 duplicates, 0 added (the one left is HEAD debt); the planted control adds 2.
- equiv_check over 423 includers: 0 differ; the planted control flags 241.

**The coordinator's, on the landed tree:**
- vland: the 18 rows plus HP5's Lock rows 0x009F33E0 / 0x009F3B00 on the guard, all 20 MATCH / RELOCATION_MATCH.
- `coordinator/defcheck.py` (new; a planted wrong self flags): no object defines a `??_7`, and no callee binds a wrong spelling.
  - 0x0099AC90 references `??_7type_info` as undefined, the same at HEAD.
- **The old-spelling census (RHP6-2):** only 3 other landed rows name an old member together with its old scope (0x00851920,
  0x009E3790, 0x009BF350). Compiled, none binds an old spelling at a target: 0x009BF350 binds the PDB `EndRender`, and the other two do
  not call the targets.
- **Tracker** against the pre-landing status: 0 new splits; 17 to agree_pdb (agree_pdb 31,629 -> 31,646). rtti_conflict stays 98;
  SHARED_PDB unchanged.
- **Catalog:** the Module of 0x00898940 / 0x008986D0 / 0x00898840 goes CGameScriptInterfaceMethods -> CGameScriptInterface
  (build_candidates.ps1).
- **Debt** (RHP6-1 / RHP6-3 / RHP6-4): 13 lines in `naming/DEBT_BY_CLASS.tsv`.

## The pilot (PILOT.md)
- **Pass rate:** 5 of 50 (10%). The generator is exhausted at 15 of 855 (1.8%).
- **What is left, by sub-shape:**
  - 258 model the class locally;
  - 204 need a header declaration first;
  - 99 are special members;
  - 93 have stand-ins with data;
  - 49 are namespaced;
  - 34 have signature mismatches;
  - 32 fail identity;
  - 23 compile failures.
- These are HP7's items: local-model ports and add-only declarations.

## Held
- **The five CScriptThing selves:** 0x004AAAF0, 0x004AAB10, 0x004AAB30, 0x004AABB0, 0x004AABF0. Their census copies split by wrapper
  spelling: `PImp->` copies are EQ (6 of 6) and `PImp.Data->` copies are NEQ (51 of 51). The 51 are respelled first (HP7).
- **The friend units** (0x00A02140; 0x009D52D0 with 0x009D5440) go to research holds (RHP6-6), with HP6's design in NOTES.md.

## Departures (accepted, recorded)
- Two definers were prechecked against the new tree only.
- One census object was reused after checking its dependencies.
- One generator rule was added after compile results; a rerun reproduced every verdict.
