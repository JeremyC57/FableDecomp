# Agent BEH48 (2026-12-07): behaviour lane after BEH47 (worktree wt_BEH48)

Tools: BEH47's tools/ copied and repointed (agentBEH48 / wt_BEH48 / claim BEH48). Changes:
- census.sh: the watchdog's pgrep is narrowed to this workspace's own lvw path.
- newpay.py: also accepts tests that print `ADDR "_TEST PASS"`.
- New tools:
  - genctor.py: the out-of-line action ctor rows.
  - genG.py: the CCombatSequence ??_G rows plus the header `_INLINE_CTOR`.
  - tri60.py: ??_G triage (header / VM / slot selves / PDB sets).
  - vstores.py: retail vftable-store sites.
  - vtcmp.py: derived vs base vftable.
  - pdbsrc.py: PDB set + address of a symbol.
  - mkgreadme.py.
trk/rec.json was rebuilt on wt_BEH48's HEAD (headrec.sh). No git was run: naming_status ran under the nogit shim, and lcnc drops the shim for land_check.
Every grade, compile, hdrcheck, pk and land_check waited on $S/LANDING_IN_PROGRESS; the DEF39 landing at 10:50 held them. No background job, lvw* dir or census
object is left.

Headers: every run's HEADERS/ is authoritative and add-only. All of them are action headers (CCreatureAction_*) or sequence headers (CCombatSequence*), the BEH lane's set;
none is in BRIEF_DEF39.md's set (def / inventory headers), and stlport/fable_containers.h is NOT edited. One header is shared by two runs:
CCreatureAction_InterruptableNearAttack.h (uNA2 / uNA3), and the copies are byte-identical (cmp). No other header appears in two runs.
New header: CCreatureAction_WalkOutOf.h (uAC3, hand-written, RULINGS_NEEDED 2). New opt-ins:
- TROLLWHACKGROUNDBASE_INLINE_CTOR, the CASTWILLENFLAMESPELL_VM_CTORS, the WALKINTO_CTOR, the MIDATTACKSIDE_OVERRIDES;
- INTERRUPTABLENEARATTACK_CTOR / _DEFAULT_CTOR;
- one `<SEQ>_INLINE_CTOR` per ??_G class (57 sequence headers).
Headers not named in the brief's list (all action / sequence headers in the BEH lane): CCreatureAction_TrollWhackGroundBase.h, _WalkInto.h, _WalkOutOf.h (new),
_CastWillEnflameSpell.h, _MidAttackSide.h and the 57 CCombatSequence*.h. Manifest names of the ??_G rows already read `scalar_deleting_destructor` /
<class> (as 0x008B5480 at HEAD), so no relabel.tsv is needed. Moved unpinned asserts are pinned at their old lines (FABLE_STATIC_ASSERT_AT).

## Landing order
All runs grade on HEAD alone, and no run's table line is witnessed by another run's row. Any order works; this one is suggested:
uAC1, uAC2, uAC3, uAC4, uNA1, uNA2, uNA3, uSG1, uSG2, uSG3, uSG4, uSG5, uAC5.
- uAC5 lands last. It needs T3PORT="008b8200:nf293" and has no T3_PULL (RULINGS_NEEDED 1).
- uNA2 and uNA3 carry the same InterruptableNearAttack.h (byte-identical).
- uAC1 pulls nf285 x2 and needs T3PORT="0090a700:nf285 0090a690:nf285". uNA1 pulls nf303 entry 152; the key address is not its row, so it needs no T3PORT.

| run | rows | kind | table | moves |
|---|---:|---|---|---:|
| uAC1 | 4 | ctors 0x00906B40 / 0x00908270 / 0x0090A700 / 0x0090A690 to the PDB reference form | - (T3_PULL nf285 x2) | 4 split_fixable -> agree_pdb |
| uAC2 | 4 | TrollTunnel ctor 0x00908160 + TrollWhackGroundBase::Initialise 0x008C5FD0 + GetEffectName 0x00908090 / 0x009081D0 | 2 delete | 1 split + 3 rtti -> agree_pdb |
| uAC3 | 4 | TrollRockAdvance::OnCreate 0x00907D00 + TrollPursue / WalkInto / WalkOutOf ctors | 1 delete, 2 replace | 3 |
| uAC4 | 2 | CastWillEnflameSpell ctors 0x008BB450 / 0x008BB500 | - | 2 |
| uNA1 | 1 | 0x00909FD0 onto headers (ends 0x008BFD60's split; GenericResponseToDrain binder) | 1 delete (T3_PULL nf303 entry 152) | 1 |
| uNA2 | 4 | InterruptableNearAttack declarers 0x00906BA0 / 0x0087C7C0 / 0x006F8610 / 0x009067B0 | - | 0 |
| uNA3 | 1 | 0x006F5C10 StatRegisterClass (the sixth declarer) | - | 0 |
| uSG1-uSG4 | 14+14+14+13 | 55 CCombatSequence ??_G rows (uDG form) | - | 55 rtti -> agree_pdb |
| uSG5 | 4 | 2 ??_G (0x008B4860 / 0x008B3FB0) + their made-up slot selves (GetName 0x008B4820, OnCreate 0x00906FE0) | 1 delete | 4 |
| uAC5 | 1 | MidAttackSide ctor 0x008B8200 | - | 1 |

80 rows, 80 ACCEPT. All-runs trksim (EXPECTED_MOVES_ALL.tsv) has 74 moves: 62 rtti_identified -> agree_pdb, 10 split_fixable -> agree_pdb, 2 agree_unverified -> agree_pdb.
Each run's EXPECTED_MOVES.tsv is its own step; the runs are independent.

## Gates (every run)
- Strict headers + strict leaf: RELOCATION_MATCH + test PASS on all 80 rows, all at the first attempt.
- pk_all NEQ=0 on every row except 0x006F5C10 (uNA3), where NEQ=1 is identical to HEAD's own object (RULINGS_NEEDED 4).
- vtgate2 GATE2 OK on every new vftable emitter. uAC2 and uSG5 respell slot selves in the same run, so their logs/vtgate2_extra.txt (VTG_EXTRA = the run's
  SELF_SYMBOLS, BEH41 precedent) is the passing log. uNA3's TU reads BAD exactly as HEAD does (logs/vtgate2_head.txt).
- hdrcheck2: every CHANGED header shows default and every macro `=same`, and every includer proof is SAME.
- wsweep: nothing missing after each run's TABLE_CHANGES.
- land_check pre (no-claim): PASS on all 13 runs, re-run after the DEF39 landing. The base headers in wt_BEH48 are cmp-equal to the main repo's, and every
  T3_PULL line is still in the main T3_PORT_QUEUE.tsv.
- ppcheck: tools/ppcheck.sh is the Alloc-row check (one ctor + one Alloc leaf, via spec.tsv), so it does not apply to these ctor / ??_G / slot rows; incproof
  covers the header side.
- Relocation symbols (logs/relocs.txt): only `??_7` vftables (data), operator new / delete, and uAC3's three ctor spellings, which its own replace lines bind.
  uNA3 reads as HEAD does.
- Object census of the retail callers of every respelt ctor (callers.py + census.sh; evidence/census_callers*.tsv, symbol names only).
Evidence files are address + mnemonic only (--no-show-raw-insn).

## Recipe notes
- Pointer-form action ctor -> PDB form: the uOC 0x008BFBE0 form (header VIRTUAL_MODEL + declaration-only `_CTOR`, defined out of line). The ctor TU
  emits the full vftable, so first check every slot self is PDB-spelled (tri60 / vtcmp). Where one is not, port it in the same run (uAC2, uSG5) and grade
  vtgate2 with VTG_EXTRA.
- A class whose header has no override list (MidAttackSide `_PROTOTYPE`, CastWillEnflameSpell `_CLASS`) needs a decls-only override / ctor opt-in in the
  class that carries the full list.
- TrollWhackGroundBase derivatives: retail inlines the base ctor, and VC7.1 drops the dead base vptr store. The TU still emits the base vftable, whose slot 12
  had a made-up self (now fixed).
- Sequence ??_G (60 HELD rows): retail stores each sequence vftable exactly twice, in the COMDAT ctor copy and in its CreateSeq allocator, both right after
  0x008B0AB0 and with no member stores (also for the three 0x2C classes). So `_INLINE_CTOR : CCombatSequenceBase(creature, target) { }` is retail's body for all 60.
- `?ctor@<X>@@` made-up binders follow a removed row-local `ctor` member: delete them when the row was the only emitter (source grep).
- The landing lock blocks env.sh itself, so even a file-writing step that sources it waits.

## Open (for the next agent)
See HELD.tsv. In short:
- 0x00908000 + 0x008C63A0 (the creature member at +0x1C8);
- 0x008BC8C0;
- three sequence ??_G rows (Whisper IsValid x2, WillForcePushLongRange's six slots);
- the CCreatureAction ??_G leads (RULINGS_NEEDED 3; 12 rows);
- 0x008BB6F0, 0x009080B0 (+ caller 0x009079C0), 0x00525CD0;
- all of scope 4 (not started).
