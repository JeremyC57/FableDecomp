# Agent BEH50 (2026-12-07): behaviour lane after BEH49 (worktree wt_BEH50)

Tools: BEH49's tools/ copied and repointed (agentBEH50 / wt_BEH50 / claim BEH50). Changes:
- New: cpre.sh (clang -fsyntax-only on a run's rows with its HEADERS overlay), immrefs.py (every imm32 / data dword that names an address, for callers that are
  not E8/E9: vftable slots, registered function pointers).
- gsub.sh takes ORACLE=<file> (a HEAD-baseline grade in a scratch dir); allsim.sh also carries each run's relabel.tsv into the union.
trk/rec.json built on wt_BEH50's HEAD (headrec.sh, nogit shim). No git was run. Every grade / compile / hdrcheck / pk / land_check waited on $S/LANDING_IN_PROGRESS.
No background job, lvw* directory or census object is left.

## Runs (uWL, uSG, uFC ready; uDS ready pending RULINGS_NEEDED 1 / 2; uSB ready pending RULINGS_NEEDED 3, GATE2 0/1 on the ruled CAnimFilterBase slot)
| run | rows | what | table | T3_PULL | moves |
|---|---:|---|---|---|---|
| uWL | 3 | CastWillLightningSpell ctors 0x008BC790 / 0x008BCA00 and ReleaseWillLightningSpell ctor 0x008BCBE0 on the shared headers, GetDef<T> template (uLS GETDEF_GLOBAL_BODY form); 0x008BCA00 / 0x008BCBE0 respelt pointer form -> PDB reference form | 1 delete (the made-up same-TU GetDef stand-in line) | nf306 (0x007A35D0 "port (same-TU body)") | split_fixable + agree_unverified -> agree_pdb |
| uSG | 1 | CastPhysicalShieldSpell ??_G 0x008BDDC0 (R48-3 copy-ctor form; the copy ctor's pick-any copy is EQ to 0x008BE430) | - | - | rtti_identified -> agree_pdb |
| uFC | 2 | 0x008B6450 -> ?Create@CCombatSequence_WillForcePushLongRange@@SI... (Ego_r + FableWin) and its binder 0x008B0D10 onto engine/CCombatSequenceBase.h | 1 replace (CreateSeq binder line) + relabel.tsv | - | split_unknown -> agree_pdb |
| uDS | 2 | the 11 beh48 base-slot derived lines: 0x006F5C10's prototype vftables get the overrides' own spellings (+ SummonerFlameSlice slot 4, same defect); 0x008C9FC0 respelt Die -> NymphGetHitDie FinishAction | - | - | rtti_conflict -> agree_pdb |
| uSB | 1 | CModeStandBase ??_G 0x00863110 (abstract class: derived-class copy helper, RULINGS_NEEDED 3) | - | - | rtti_identified -> agree_pdb |

9 rows. EXPECTED_MOVES_ALL.tsv (one trksim over the union): 6 moves -> agree_pdb (2 rtti_identified, 1 rtti_conflict, 1 split_fixable, 1 split_unknown,
1 agree_unverified), equal to the sum of the runs' own EXPECTED_MOVES (no interaction).

## Landing order
Independent: no run's row includes another run's edited header, every table line a run changes is witnessed by its own row, no T3 line holds any row.
Suggested: uWL, uSG, uFC, uDS, uSB (uSB after RULINGS_NEEDED 3; uDS after RULINGS_NEEDED 1 / 2).

## Headers (each run's HEADERS/ is authoritative; all add-only)
- uWL: CCreatureAction_CastWillLightningSpell.h (`_VM_CTORS`), CCreatureAction_ReleaseWillLightningSpell.h (`_VM_CTOR`; one plain assert pinned at 30).
- uFC: CCombatSequence_WillForcePushLongRange.h (`_CREATE`), CCombatSequenceBase.h (`_STATREGISTERCLASS`).
- uDS: CCreatureAction_ScreamerDrainAttack.h (`_CLONE`), CCreatureAction_NymphGetHitDie.h (`_FINISHACTION`), CCreatureAction_NymphGetHit.h (`_OVERRIDES`; assert pinned
  at 14), CCombatAction_StrikeResponseScorpionKing.h (`_INITIALISE`), CCreatureAction_GenericFireProjectileWeapon.h (`_PROTOTYPE_FINISHACTION`; asserts pinned at 12 / 61),
  CCombatAction_GenericStrikeResponseBase.h (`_ISALWAYSPHYSICSPUSHABLE`), CCreatureAction_SummonerFlameSlice.h (`_FINISHACTION`; asserts pinned at 15 / 48 / 49).
- uSG, uSB: none.
No header is in two runs. None of the 11 is in BRIEF_DEF41.md's set (DEF40's: def / inventory headers and stlport; CWorld.h / CThingManager.h stay BEH);
stlport/fable_containers.h is not edited. Every overlay's base header and every row's orig/ source in wt_BEH50 is cmp-equal to the main repo's (re-checked after the DEF42 landing at 12-07;
the only dependency that moved is stlport/fable_containers.h: DEF42's add-only mem_fun1_t / bind2nd opt-ins, which no row here defines), every assert typedef
name is unchanged (script check: the pinned lines equal the old __LINE__ names).

## Gates (every run)
- Strict headers + strict leaf: RELOCATION_MATCH + test PASS on all 9 rows (each run's logs/vland_s*.log is the final grade of the final source).
- pk_all: NEQ=0 on 8 rows (uSB: six EQ_AMBIG lines with equal-length EQ targets, R-WFB1-AMBIG, symeq-identical to the landed 0x008CC310 object); 0x006F5C10 NEQ=1 (?_M_decrement@?$_Rb_global@_N@std@@..., STLport), present at HEAD too (uDS evidence/PK_head_006f5c10.tsv): no gained NEQ.
  uWL: each TU's GetDef<T> pick-any copy EQ to 0x007A35D0; uSG: the copy ctor EQ to 0x008BE430 (evidence/pk_eq_lines.tsv).
- vtgate2 (logs/vtgate2.txt HEAD bindings, logs/vtgate2_extra.txt VTG_EXTRA = SELF_SYMBOLS): GATE2 OK on uWL 3/3, uSG, uFC 2/2, uDS 0x008C9FC0.
  0x006F5C10 (uDS): 996 BAD slots at HEAD, 981 now, 0 new (RULINGS_NEEDED 1). 0x00863110 (uSB): only ??_7CAnimFilterBase slot 2, the /Os debt landing beh43
  ruling 2 covers for 0x008CC310 (same object shape).
- hdrcheck2: default and every pre-existing macro `=same` on all 11 headers; the new GENERICSTRIKERESPONSEBASE_ISALWAYSPHYSICSPUSHABLE reads DIFF (unguarded class,
  RULINGS_NEEDED 2, the R49-1 case). Includer proofs: uWL 10/10, uFC 345/345, uDS 28/28 SAME.
- Relocation symbols (logs/relocs.txt): bound callees, ??_7 / data, ??3, the def-lane CVectorMap LowerBound (uWL, as every GetTC row); 0x008B0D10 lists HEAD's
  made-up CreateSeq* lines (all bound). The 11 uDS slot symbols are vftable relocations, checked by vtgate2 / slotderive, not XCHECK.
- Slot derivation (uDS logs/slotderive_006f5c10.txt): the 11 slots give own-class single-target pairs; no other binding of any of them.
- Callers (evidence/callers_scan.tsv per run): E8/E9 + imm32 scans; every landed caller already binds the new spelling or is in no compiled row.
- wsweep: nothing missing in any run.
- land_check pre: the STOCK land_check (shim stripped) stops on every run at exactly one item, `holds: no claim line starts with 'BEH50'`
  (COORDINATION_CLAIMS has no BEH50 line yet). The no-claim copy (differs only by the claim check and a T3PORT switch, T3PORT unset in every call) PASS on all five.

## Findings / recipe
- The uLS GETDEF_GLOBAL_BODY form ports every same-TU GetDef stand-in definer on the first grade (three rows). Retiring the stand-ins lets the made-up GetDef table
  line go and pulls nf306.
- A static `Create` factory that inlines an inline ctor (sequence factories): declare it in the sequence header (`_CREATE`) and define it with the uFP `_INLINE_CTOR`;
  the binder needs the shared CCombatSequenceBase.h (new `_STATREGISTERCLASS`) to name `CCombatSequence_X::Create`. 62 more factories follow the same form.
- Base-slot derived lines come from prototype vftables (0x006F5C10) whose models do not declare the override: one declaration-only opt-in per override, defined by
  the emitting row. An override inherited from an intermediate base goes on that base's header (GenericFireProjectileWeapon, GenericStrikeResponseBase).
- An abstract class (retail _purecall slot) cannot take the R48-3 helper; a concrete derived class's implicit copy ctor emits the base's vftable and ??_G (uSB).
- 0x008C9FC0 bound 0x008ED830's PDB name (?FinishAction@CCreatureAction_Die@@UAEXXZ): one name, two addresses. The RTTI-port label and both PDBs give NymphGetHitDie.

## Held / not done (HELD.tsv)
0x00859A20's public-FinishAction callers (a ~30-row port family), the other 62 Create factories, 0x00525CD0 (DEF42 was landing at hand-back: its mem_fun1_t / bind2nd opt-ins are now in main, so the row is unblocked, but it was not attempted on this worktree), the rest of the PRIORITY beh50 queue and
scope 4, the pool (57): context. Leads seen here are in NAME_FIXES.tsv (NymphGetHitDie / MazeDoForcePush / Die slot selves, the CModeStandBase ctor / dtor).
