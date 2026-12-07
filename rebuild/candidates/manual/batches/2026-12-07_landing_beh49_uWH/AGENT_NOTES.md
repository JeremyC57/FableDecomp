# Agent BEH49 (2026-12-07): behaviour lane after BEH48 (worktree wt_BEH49)

Tools: BEH48's tools/ copied and repointed (agentBEH49 / wt_BEH49 / claim BEH49). Changes:
- post2.sh also writes logs/vtgate2_extra.txt (VTG_EXTRA = the run's SELF_SYMBOLS) for every row.
- finish.sh runs wsweep.py on the graded objects before deleting them.
- New: hdr.sh (hdrcheck2 + includer proof), vtbad.sh (vftable slots whose bound spelling is in no PDB set), allsim.sh (one trksim over the union of runs ->
  EXPECTED_MOVES_ALL.tsv).
- land_check_noclaim.py (local copy) differs from the worktree's coordinator/land_check.py only by the claim check (skipped) and the T3PORT switch (diffed).
  The real `pre` stops at holds until each run's T3_PULL lines are retired: every run here pulls its own T3 lines (exact lines in T3_PULL.tsv).
trk/rec.json rebuilt on wt_BEH49's HEAD (headrec.sh, nogit shim). No git was run; lcnc drops the shim for land_check. Every grade / compile / hdrcheck / pk /
land_check waited on $S/LANDING_IN_PROGRESS. No background job, lvw* dir or census object is left.

Headers (every run's HEADERS/ is authoritative and add-only; all are BEH-lane action / sequence headers, none in BRIEF_DEF40.md's set (def / inventory
headers, CWorld.h, CThingManager.h); stlport/fable_containers.h is NOT edited):
- uWH: CCombatSequenceWhisperAttackBigCombo.h, CCombatSequenceWhisperAttack360.h (`_INLINE_CTOR`, genG form).
- uFP: CCombatSequence_WillForcePushLongRange.h (new `_VIRTUAL_MODEL` + `_OVERRIDES` + `_INLINE_CTOR`; RULINGS_NEEDED 1).
- uTG: CCreatureAction_TrollWhackGroundBase.h (new `_PERFORMACTION_BODY`).
- uLS: CCreatureAction_CastWillLightningSpell.h (new `_VM_CTOR`).
- uTP: CCreatureAction_TrollProjectileAttack.h (new `_CTOR` and `_ANIMNAME`; four moved asserts re-pinned with FABLE_STATIC_ASSERT_AT at their old lines).
- uPS: CCreatureAction_CastPhysicalShieldSpell.h (new `_OVERRIDES`).
- uGA: no header.
No header appears in two runs. uGA's 0x00908460 and uTP include CCreatureAction_TrollWhackGroundBase.h, which uTG edits add-only (an opt-in they do not
define), so they grade the same on HEAD and on HEAD + uTG.

## Landing order
uWH, uFP, uTG, uGA, uTP, uPS (any order; each grades on HEAD alone and no run's table line is witnessed by another run's row), then uLS LAST: it pulls
nf293's FAMILY UNIT line (keyed at 0x008BC8C0 since R48-1); with uWH, uFP and uTG every member R48-1 lists is ported. Suggested:
uWH, uFP, uTG, uGA, uTP, uPS, uLS (33 rows).

| run | rows | kind | T3_PULL | table | moves |
|---|---:|---|---|---|---:|
| uWH | 4 | Whisper IsValid 0x00908D80 / 0x00908D90 + ??_G 0x008B4AE0 / 0x008B4B60 | nf324 x2 | - | 4 rtti -> agree_pdb |
| uFP | 7 | WillForcePushLongRange slot selves 0x008B5370..0x008B53C0 + ??_G 0x008B53D0 | nf324 x6 | - | 7 rtti -> agree_pdb |
| uTG | 3 | TrollAngryGroundPound PerformAction 0x008C63A0 + ctor 0x00908000 + ??_G 0x00908480 | nf319 / nf322 / nF325 (0x008C63A0) | 1 delete (DoBase binder) | 2 rtti + 2 split -> agree_pdb (incl. 0x008C61C0) |
| uLS | 1 | CastWillLightningSpell ctor 0x008BC8C0 | nf293 (FAMILY UNIT) | - | 1 split -> agree_pdb |
| uGA | 12 | the R48-3 CCreatureAction `??_G` leads (11 of the brief's 12 + 0x008BE070 found here; 0x00908480 is in uTG) | - | - | 12 rtti -> agree_pdb |
| uTP | 5 | TrollProjectileAttack ctor 0x009080B0 + caller 0x009079C0 + Clone 0x009085B0 / GetEffectName 0x00908140 / ??_G 0x009084A0 | - | 1 replace, 1 delete | 1 unverified + 3 rtti + 1 split (0x0099EFE0) -> agree_pdb |
| uPS | 1 | CastPhysicalShieldSpell ctor 0x008BB6F0 | - | - | 1 split -> agree_pdb |

uTG also carries the TrollAngryGroundPound ??_G 0x00908480 (3 rows; its vftable's slot 3 is ported there). All-runs trksim (EXPECTED_MOVES_ALL.tsv): 34 moves,
28 rtti_identified / 5 split_fixable / 1 agree_unverified -> agree_pdb, equal to the sum of the runs' own EXPECTED_MOVES (no interaction).

T3PORT for the local no-claim pre: uWH "00908d80:nf324 00908d90:nf324"; uFP "008b5370:nf324 ... 008b53c0:nf324"; uTG "008c63a0:nf319 008c63a0:nf322
008c63a0:nF325"; uLS "008bc8c0:nf293".

## Gates (every run)
- Strict headers + strict leaf: MATCH / RELOCATION_MATCH + test PASS on all 33 rows (vland logs/vland_s1.log or vland_s2.log, the final grade).
- pk_all NEQ=0 on every row (uLS: the GetDef<T> pick-any copy is EQ to 0x007A35D0, evidence/pk_eq_lines.tsv).
- vtgate2: every run respells its own slot selves, so logs/vtgate2_extra.txt (VTG_EXTRA = SELF_SYMBOLS) is the passing log; logs/vtgate2.txt (HEAD bindings)
  shows only those slots BAD. ??_G slot 0 passes on bytes.
- hdrcheck2: default and every pre-existing macro `=same` (uFP's new `_VIRTUAL_MODEL` reads DIFF by design: RULINGS_NEEDED 1); includer proofs all SAME.
- Relocation symbols (logs/relocs.txt): bound callees, ??_7 / data, operator delete, the def-lane LowerBound in uLS (as every GetTC row).
- wsweep: nothing missing. land_check pre (no-claim, T3PORT): PASS on every run.
- Callers: callers.py (E8/E9 scan) per respelt address; the two ctors have one call site each, whose rows already bind the PDB spelling (evidence/callers_scan.tsv).

## Findings / recipe
- Whisper IsValid: `GetTarget().GetTypeFlags() & 0x20` (FableWin inline accessors). No PDB set names a member for type bit 0x20 (full search of CThing /
  CThingPhysical / CThingGameObject / CThingCreatureBase names with Player / Hero / Type, and IsThingOfType: 33 hits, none a flag test). VC7.1 gives retail's
  byte load (`mov al,[eax+6Ch]; shr al,5; not al; and al,1`) only from `if (x & 0x20) return false; return true;`; `return !(x & 0x20)` / `== 0` keep a dword
  load (trials b1..b4).
- +0x1C8 of the troll creature: CThingAICreature's bitfield byte (Ego_r +0x1F8; bit 6 = ImmuneToAttack), written by the inline FableWin SetAsImmuneToAttack.
- A derived action that inlines its base's out-of-line virtual (TrollAngryGroundPound -> TrollWhackGroundBase::PerformAction = `jmp WhackGround`): an
  in-class body opt-in on the base header, used only by the inlining row.
- GetDef<T> visibility matters beyond inlining: with only a declaration, VC7.1 treats &def as escaped and re-reads def.Object after every call; with the
  noinline body in the TU (GETDEF_GLOBAL_BODY) it keeps it in ebx as retail does. The landed stand-ins that define a strong same-TU GetDef under
  auto_inline(off) reproduce this for the same reason (0x008BC790 / 0x008BCA00 / 0x008BCBE0: leads).
- R48-3 `??_G` rows: `return new C(source);` in an unnamed-namespace helper (genGA.py). Take the define block of the class's landed Clone row; where that Clone row
  still models the class locally, use the class's ported ctor row (SRCROW). The implicit copy constructor also lands in the object as a pick-any COMDAT with no
  retail address (NOADDR); the HEAD Clone row 0x008C01E0 emits the same COMDAT (checked with llvm-nm).
- A pack(1) header whose implicit copy constructor retail expands: a named pad member is copied too and VC7.1 stops expanding the copy; unnamed bit-fields
  (`unsigned char : 8, : 8, : 8;`) keep the offsets and are not copied (uTP; RULINGS_NEEDED 3).
- `SetCombatAnimation(CCharString("X"))` reuses eax for the temporary; retail's `lea ecx,[esp+..]; push ecx` needs a named local (uPS; GOTCHAS 2026-12-07).

## Held / not done (HELD.tsv)
0x00525CD0 (HEADER_REQUESTS 1: STLport mem_fun1_t / binder2nd / bind2nd; and the made-up callee name at 0x005271B0); the leads found here (0x008BDDC0 ??_G,
the GetDef stand-in definers 0x008BC790 / 0x008BCA00 / 0x008BCBE0, 0x008B6450); the 11 base-slot derived lines; all of scope 4 (context).
No relabel.tsv is needed: the manifest names of all 33 rows already read the member (`scalar_deleting_destructor' / IsValid / GetZone / Clone / ...) and the real class (checked against wt_BEH49's functions.tsv). After the 12:02 landing every base header of the seven overlays and fable_string.h is cmp-equal to the main repo's, all 12 T3_PULL lines are still in the main T3_PORT_QUEUE.tsv, the three replaced / deleted table lines are still in the main reloc_bindings.tsv, and land_check pre (no-claim) was re-run on every run after it: PASS x7. trk/rec.json was deleted at hand-back (rebuild it with tools/headrec.sh).
