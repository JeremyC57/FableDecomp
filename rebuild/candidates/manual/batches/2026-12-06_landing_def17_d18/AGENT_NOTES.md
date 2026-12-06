# Agent DEF17 (2026-12-06): the def lane after DEF16 (worktree $S/w23/wt_DEF17, HEAD 81d9989781)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/d18 | 0x0067BFB0 -> one-argument Transfer<std::list<CReactionMatch*> > (released by the granted `_List_base` opt-in), 0x004AB420 -> ~_List_base<CReactionMatch*> + TABLE_CHANGES delete x2 + HAND rewitness x1 + relabel x2 + fable_containers.h diff | **READY with RULINGS 1**: RM PASS strict x2, pk 0 NEQ x2, vtgate 0 vftables, relsym 0 problems, hdrcheck2 =same (only the new macro DIFF), ppcheck rows same + 22,511 landed includers 0 differing, land_check pre: claim-only FAIL, rest PASS; tracker = EXPECTED_MOVES (3) |
| runs/d18b | 0x0040EFB0 self -> Ego_r + FableWin ?TransferBinaryIn@?$CPersistTraits@M@@QAEXAAVCMemoryDataInputStream@@AAM@Z | **HELD on T3 nf300** (land_check rest FAIL holds: family unit): RM PASS strict, pk 0 NEQ, relsym 0, no header change; RULINGS 2 |
| runs/c1 | 0x013B8A98 / 0x013B8AAC campaign run 1: the emitter census (53 objects compiled, retail xref cross-check) | done (measurement; no rows) |
| held | 0x0062AE50 (recompiled, still 132 v 126 insns), 0x0062B8E0 / BB70 (0x005CC091 still a stand-in, T3 nf423), 0x0062CBB0 (HEADER_REQUESTS), 0x0062D190 (not re-attempted), 0x0062A180 + quest-script rows (not run, context) | HELD.tsv |

I ran no git command, wrote only under $A (and one stray `cp` to /tmp/dummy, deleted at once), killed no process, and waited on every LANDING_IN_PROGRESS.

**Landing order:** runs/d18 as one commit (2 rows + the fable_containers.h unified diff `runs/d18/fable_containers_LIST_BASE_CTOR.diff` merged with BEH20's
`_BITSET_CTOR` block, TABLE_CHANGES deletes x2, HAND_TABLE_CHANGES rewitness, relabel.tsv). Then runs/d18b once RULINGS 2 releases nf300 for it (independent
of d18: different rows, no header). runs/c1 lands nothing.

**T3_PORT_QUEUE:** runs/d18 fixes nf374 (T3_PORT_QUEUE.tsv line 2738) `0x006782B0` ("binder 0x0067BFB0: stand-in class/namespace in the binder"): 0x0067BFB0 now binds the PDB
traits spellings and the two stand-in lines are deleted. runs/d18b touches nf300 line 474 (0x0040EFB0 in the family list) without closing it.

**Headers:** stlport/fable_containers.h only (granted for this opt-in by ruling 2; BEH20's set names this file for its own `_BITSET_CTOR` block, so the diff is
hand-back as a unified diff against the main tree, which equalled my worktree copy). No other header edited. COpinionReactionManager.h (wanted for 0x004AC800)
is not in my set and not in BRIEF_BEH20's (grep 0): HEADER_REQUESTS 3, not edited.

## Findings / recipes
- **0x0067BFB0's null store:** STLport's `_List_base(const _Alloc&) : _M_node(alloc, 0)` stores 0 into the frame list before malloc because the list's address
  escapes later (the traits `this`); retail never stores it. Constructing the proxy from an already-built head (`_M_node(alloc, _M_create_head())`, the helper
  allocating and self-linking) gives retail's `push 0Ch ; call malloc ; mov [eax],eax ; mov [eax+4],eax ; mov [esp+8],eax` exactly (cmpfn 38 v 38, then strict
  RM). The helper name is invented: RULINGS 1.
- **0x004AB420 element type has two sources:** ~COpinionReactionManager 0x004AC800 calls it on member Reactions (+0x58, Ego_r.pdb `list<CReactionMatch *>`)
  and 0x0067BFB0 on its PDB-named list<CReactionMatch*>; so no descriptive line (the brief's condition). The explicit instantiation of the default
  ~_List_base builds /O2 with clear() inlined, as retail.
- **0x0040EFB0** grades on the same `template<> __declspec(noinline) inline` float specialisation 0x0067C200 already carries (identical text, ODR-safe),
  emitted through an address-taking helper (0x0040F7E0's nf86 / nf88 form). A strong definition would collide with 0x0067C200's pick-any copy.
- **0x004AC800 still emits `??1CReactionMatchList@@QAE@XZ`** (nm), so that binder line cannot be deleted with 0x0067BFB0; HAND_TABLE_CHANGES re-witnesses it.
  0x0067CE50 (COpinionReactionManagerDef::operator=) uses the same row-local CReactionMatchList stand-in for member Matches (its operator= 0x0067CF40):
  a third emitter family for the next list<CReactionMatch*> port (not verified by compile).
- **0x00678250's self is made-up** (QBE, two-argument `?$list@PAVCReactionMatch@@@std@@`): with d18 it becomes split_fixable (NAME_FIXES 1, a self respell).
- **Tracker measuring:** the sandbox does not add the lines the lander derives, so the derived ones were appended by hand (trk/d18only); without them
  0x00678250 reads agree_std (its only other spelling deleted), an artefact.
- **Census:** the token grep misses rows reaching the global through a header accessor (`GetPreviousSelected`): 0x0054AC90 and 0x00559A90 emit the
  target 1V spelling. A retail operand scan (runs/c1/RETAIL_XREFS.tsv) catches them; use it for the later runs.
- gen/ = DEF16's set retargeted (agentDEF17, wt_DEF17) + census8a98.sh. trk rec.json files deleted (moves kept in runs/*/evidence/TRACKER_MOVES.txt).
