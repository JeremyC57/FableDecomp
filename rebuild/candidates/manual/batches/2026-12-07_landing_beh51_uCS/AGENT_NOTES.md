# Agent BEH51 (2026-12-07): behaviour lane after BEH50 (worktree wt_BEH51)

Tools: BEH50's tools/ copied and repointed (agentBEH51 / wt_BEH51 / claim BEH51). New: rd.py (read retail dwords, e.g. vftable slots), gencs.py
(the uFC factory form generated per class: row, header `_CREATE`, binder respell, table / relabel / SELF_SYMBOLS lines). trk/rec.json built on wt_BEH51's
HEAD (headrec.sh, nogit shim). No git was run. Every grade / compile / hdrcheck / pk / land_check waited on $S/LANDING_IN_PROGRESS. land_check ran
with the shim stripped from PATH. No background job is left; the lvw_* grade directories, shadow dirs, lc/*/headwd and the trksim dumps are deleted.

## Runs (both ready; uLU pending RULINGS_NEEDED R51-A..D)
| run | rows | what | table | T3_PULL | moves |
|---|---:|---|---|---|---|
| uLU | 5 | 0x00525CD0 OnLevelsUnload ported (CThingManager.h new `_LEVELSUNLOAD`, CThing.h ORIGINAL_VTABLE, STLport + DEF42 functors); 0x005271B0 -> `??_9@$BKM@AE` (vcall{172} thunk, Option S thin row); 0x00525D90 includes the owner TU (R37-4's NEQ OnLevelsUnload copy now EQ); 0x005252B0 self -> PDB private reference form; 0x004FEEC0 binds the PDB OnLevelsUnload | 2 replace + 1 delete; relabel | nf310 (0x00525CD0 line) | 005252b0 split_unknown, 00525cd0 split_fixable -> agree_pdb; 005271b0 split_unknown -> agree_std |
| uCS | 63 | the other 62 combat-sequence factories -> `<class>::Create` (uFC form; 22 made-up class names corrected from the stored vftable's RTTI) + the binder 0x008B0D10 | 62 replace; relabel | - | 62 split_unknown -> agree_pdb |

68 rows. EXPECTED_MOVES_ALL.tsv (allsim over the union): 65 moves (63 + 1 -> agree_pdb from split_unknown, 1 split_fixable -> agree_pdb, 1 -> agree_std),
equal to the sum of the runs' own EXPECTED_MOVES.

## Landing order
Independent (no shared row, header or table line). Suggested: uCS (clean), then uLU after R51-A..D, with the nf310 line pulled before pre.
uLU's 0x005271B0 / 0x00525D90 `#include` 0x00525CD0's row: land the three together (land_scripted writes all rows before grading); my grades
used a copy of the new 0x00525CD0 source at the include path (work/uLU/gradeaid, outside the run).

## Headers (each run's HEADERS/ is authoritative; all add-only)
- uLU: engine/CThingManager.h (`FABLE_RETAIL_CTHINGMANAGER_LEVELSUNLOAD`; declarations only, `public:` restored after the private member).
- uCS: 62 engine/CCombatSequence*.h (`_CREATE` each, inside `_VIRTUAL_MODEL`); CCombatSequence_WillPhysicalShieldNonMelee.h also `_INLINE_CTOR`
  (FableWin ctor, one PDB) with its three plain asserts pinned at their old lines.
CThingManager.h is BEH's (BRIEF_DEF43: "CWorld.h and CThingManager.h stay with the BEH lane"); no CCombatSequence header is in DEF43's set; stlport/ and
fable_algorithm.h untouched (DEF42's opt-ins used as they are). No header is in both runs.

## Gates (per run README)
- Strict headers + strict leaf: uCS 63/63 RELOCATION_MATCH + PASS; uLU 0x00525CD0 / 0x005271B0 / 0x00525D90 strict, 0x005252B0 / 0x004FEEC0 strict leaf only
  (row-local respells, R51-C).
- pk_all vs HEAD: uCS NEQ=0 everywhere, gained ??_G copies EQ, no EQ_AMBIG. uLU: one NEQ per object, the SaveThings stand-in (R51-A); every other copy EQ.
- vtgate2 GATE2 OK on both (uLU emits no vftable). hdrcheck2 =same (uLU's new macro DIFF on its own, R51-B); includer proofs 108/108 and 304/304 SAME.
- Relocation symbols: logs/relocs.txt per run. Callers: evidence/callers_scan.tsv per run (E8/E9 + imm32).
- land_check pre (stock, shim stripped): both stop at exactly `holds: no claim line starts with 'BEH51'`. The no-claim copy PASS on uCS (T3PORT unset) and
  on uLU with T3PORT=00525cd0:nf310 (the T3_PULL line; stock would also hold on it until it is pulled).

## Findings / recipe
- A member pointer to a virtual (mem_fun(&CThing::OnLevelUnload)) is the VC7.1 vcall thunk `??_9@$B<off>@AE` (no class in the name), emitted as a pick-any
  COMDAT by the TU that takes it: the made-up callee 0x005271B0 was that thunk (Ego_d spells its debug twin ??_9CThing@@$BLI@AE).
- Visible same-TU bodies decide escape: 0x00525CD0 needs SaveThings' body, 0x00525D90 needs OnLevelsUnload's. Including the owner's row (same retail
  object) gives the latter for free and makes the copy EQ; the former needs the 0x005252B0 -> 0x005239C0 chain (R51-A).
- Factory classes: read the class from the vftable the factory stores (data_vas RTTI), not from the registered string: 22 made-up CreateSeq names were not
  the class (BanditAttackShort = CCombatSequence_BanditAttackNear, WhisperLunge = CCombatSequenceWhisperLunge, TwoStrike = CCombatSequence2StrikeCombo, ...).
- One run must own the binder 0x008B0D10: every factory respell edits it, so splitting would make later runs stale.

## Queue lines (NAME_FIXES_QUEUE `PRIORITY beh51`, 15 lines)
uLU closes the 0x00525CD0 line; uCS closes the "62 CreateSeq* / Create factories" line. The other 13 are in HELD.tsv.

## Grade warnings
No RELOC_IDENTITY anywhere. uCS: 63 RELOC_NAME (the binder / factories call names the table binds only after this run) and 62 STANDIN_LEAF (the manifest
still names each factory `_global::Alloc_CCombatSequence_<X>`; relabel.tsv fixes it at landing, as uFC's one). uLU: RELOC_NAME on the thunk / OnLevelsUnload
calls; SHARED_HEADER_AVAILABLE on the two row-local respells (R51-C). uCS class identity: all 62 classes equal the RTTI class of the vftable the factory
stores (uCS/evidence/class_from_vftable.tsv). uLU's 0x00525D90 shape (own function + an owner-row include) has landed precedents (0x008385B0 CThingNoise::Create,
0x00837C70); land_scripted copies every run row over the tree before it grades, so the includes resolve to the new 0x00525CD0 at landing.

## Held / not done (HELD.tsv)
Scope 2 (BEH50's nine NAME_FIXES leads), the 0x00859A20 callers, scope 4, the older queue lines and the pool: not started (context).
