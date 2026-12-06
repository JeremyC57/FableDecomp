# runs/u4C9030 (agent BEH24, 2026-12-06): the rest of the 0x004C9030 unit, as one landing

Worktree HEAD 5359bb8e05 (BEH23 rsN landed). Grade: vland strict headers + strict leaf, `--recheck-landed`, HOVL = `HEADERS/` (src/ mirrors
rows/ via syncsrc.sh; the Create row's `#include` of the 0x00838530 ctor row falls through to HEAD's landed copy). `logs/vland_new.log`:
13 rows, 11 RELOCATION_MATCH + 2 MATCH, every test PASS, 0 RELOC_IDENTITY. WARNs: STANDIN_LEAF on the three thin `??_G` rows (catalog
`scalar_deleting_destructor`, as rsV / held_rsVd / rsN) and RELOC_NAME on 0x008385B0 for 0x00749800's catalog label, which relabel.tsv fixes.

| address | role | old self | new self | grade | vtgate2 |
|---|---|---|---|---|---|
| 0x004C9030 | rsC ctor (+ the 0x004C73B0 operator delete row, ruling 3) | `??0CThing@@QAE@K@Z` | `??0CThing@@IAE@K@Z` | RELOCATION_MATCH | OK |
| 0x005296B0 | rsPC ctor | unchanged | `??0CThingPhysical@@QAE@K@Z` | RELOCATION_MATCH | OK |
| 0x005297D0 | rsPC thin ??_G | made-up `?ScalarDeletingDestructor@CThingPhysical@@QAEPAXI@Z` | `??_GCThingPhysical@@UAEPAXI@Z` | RELOCATION_MATCH | OK |
| 0x004C8310 | held_dtor (NoThings; + operator delete row, new here) | unchanged | `??1CThing@@MAE@XZ` | RELOCATION_MATCH | OK |
| 0x004CD3E0 | thin ??_GCThing of 0x004C9030 | made-up `?CThing_scalar_deleting_destructor@@YIPAXPAVCThing@@HI@Z` | `??_GCThing@@MAEPAXI@Z` | RELOCATION_MATCH | OK |
| 0x00836A50 | ~CThingSoundEmitter (nf310 1030) | unchanged | `??1CThingSoundEmitter@@UAE@XZ` | RELOCATION_MATCH | OK (was BAD) |
| 0x006A5D50 | ~CThingPhysical | unchanged | `??1CThingPhysical@@UAE@XZ` | RELOCATION_MATCH | BAD slot 0 only: R-LINKORDER-1 below |
| 0x008367B0 | CThingSoundEmitter ctor (new port) | `??0CThingSoundEmitter@@QAE@XZ` | same | RELOCATION_MATCH | OK |
| 0x008385B0 | CThingNoise::Create (new port; nf437 line 3093 row) | same | `?Create@CThingNoise@@SIPAV1@JABVC3DVector@@M@Z` | RELOCATION_MATCH | OK |
| 0x00836780 | slot 19 (new respell) | made-up `?WorldUpdate@CThingSoundEmitter@@QAEEXZ` | `?WorldUpdate@CThingSoundEmitter@@UAE_NXZ` | RELOCATION_MATCH | OK |
| 0x00836BD0 | slot 27 (new respell) | made-up `?DrawIsDrawable@CThingSoundEmitter@@QAE_NXZ` | `?DrawIsDrawable@CThingSoundEmitter@@UBE_NXZ` (FableWin, one PDB) | MATCH | OK |
| 0x00836C10 | thin ??_GCThingSoundEmitter of 0x008367B0 (new) | made-up `?ScalarDeletingDestructor@CThingSoundEmitter@@QAEPAXI@Z` | `??_GCThingSoundEmitter@@UAEPAXI@Z` | RELOCATION_MATCH | OK |
| 0x00749800 | CTCNoise::SetDistanceCanBeHeardFrom (new respell) | made-up `?M@C_00749800@@QAEXK@Z` | `?SetDistanceCanBeHeardFrom@CTCNoise@@QAEXM@Z` | MATCH | OK |

vtgate2 run with `VTG_EXTRA=SELF_SYMBOLS.tsv` on every object (`logs/vtgate2.txt`): 12 GATE2 OK, 0x006A5D50 BAD on slot 0 only.
Tests: the rows keep HEAD's registered PassPatterns (respelt rows use HEAD's tests: `00836780_TEST PASS`, `PASS_00836bd0`, `PASS_00836c10`,
`OK_00749800`); new tests here: 0x004C9030, 0x004C8310, 0x005297D0 (BEH23's) and 0x008385B0 (host model, `008385b0_TEST PASS`).
Flags: 0x008385B0 is registered with CompilerFlags `/Gr`; new_payload.json keeps it. The port's bytes are EQ 303 with and without `/Gr`
(every callee is declared with its convention): the 13-row grade (`logs/vland_new.log`) ran it without, and `logs/vland_008385b0_Gr.log`
re-grades it with `/Gr` (RELOCATION_MATCH PASS, strict headers + strict leaf).

## Every binder of 0x004C9030 / 0x004C8310 (retail census, `logs/pairs.txt` + HEAD census objects)
Retail E8/E9 callers of 0x004C9030: 0x004CA1D0, 0x004CD4D0, 0x005296B0, 0x008367B0, 0x00838530, 0x008385B0. After the unit every one binds
`??0CThing@@IAE@K@Z`: 0x005296B0 / 0x008367B0 / 0x008385B0 here (pairs.txt), 0x004CA1D0 / 0x004CD4D0 / 0x00838530 at HEAD (HEAD objects
compiled for the census: IAE). Callers of 0x004C8310: 0x004CD3E0, 0x006A5D50 (jmp), 0x00836A50, 0x00838740: all bind `??1CThing@@MAE@XZ`
(the first three here, 0x00838740 landed in rsN). 0x004C9030 and 0x004C8310 bind `?NoThings@CThing@@2JA` 0x013B8A20.
No landed row outside the unit `#include`s any of the 13 rows' HEAD files (grep of rebuild/src and rebuild/tests), so landing changes
no other object. Pre-existing, outside the unit: 0x00529B00, 0x007031C0 and 0x00837C70 call 0x005296B0 (CThingPhysical's ctor) through a local model's
`??0CThing@@QAE@J@Z` (untabled; NAME_FIXES.tsv).

## Ruling 3: the ??_GCThing census (`logs/gthing_census.txt`, `logs/symeq.txt`)
Candidates: 153 landed rows (every row defining a CThing / CThing* ctor or dtor, a local CThing with a virtual or inline ~CThing or an inline
CThing ctor body, every thin row including a CThing* row, plus 0x004C7380 / 0x004CD3E0 / 0x004CD4D0), compiled at HEAD with vland
--recheck-landed (all RELOCATION_MATCH / MATCH). Only 0x004C9030 and 0x004C8310 define `??_7CThing` / `??_GCThing` at HEAD; no other landed
object emits a ??_GCThing. In this run the three definers 0x004C9030, 0x004CD3E0 and 0x004C8310 emit identical copies (symeq 29688c67ac0b:
`call ??1CThing@@MAE@XZ`, then `push esi ; call ??_V@YAXPAX@Z ; add esp,4`, retail 0x004CD3E0's form; vtgate2 slot 0 EQ 28). For 0x004C8310
that needed a change: its dtor TU now also includes the 0x004C73B0 operator delete row (with `FABLE_RETAIL_CTHING_OPERATORDELETE`), as the ctor
row does; before, its copy called the global `??3@YAXPAX@Z`. The dtor bytes are unchanged (EQ 412). No copy needs R-LINKORDER-1.
Option S note: `??3CThing@@KIXPAX@Z` is now defined by 0x004C73B0 (its self), 0x004C9030 and 0x004C8310 (the same body, one retail TU).

## R-LINKORDER-1 record: ??_GCThingPhysical@@UAEPAXI@Z (0x006A5D50, landing beh23_rsN ruling 2), all four conditions
1. **Compiler-generated, vtable-reached.** `??_G` is the scalar deleting destructor; `logs/evidence/retail_refs.txt`: one absolute reference
   to 0x005297D0 in the image, the `??_7CThingPhysical@@6B@` slot 0 at 0x01244E84; no rel32 call or jmp targets it.
2. **Retail's bytes prove the link order** (`logs/evidence/`): retail slot 0 = 0x005297D0, 28 bytes in the call form
   (`retail_005297d0.dis`: `call 0x006A5D50 ; test [esp+8],1 ; je ; mov ecx,esi ; call 0x004C73B0`): ~CThingPhysical is not inlined, so the
   emitting TU did not define it. 0x005297D0 sits in the 0x005296B0 ctor TU's block. The dtor 0x006A5D50 (`retail_006a5d50.dis`) stores the
   vptr `mov [esi],0x01244E84`, so its own TU had to emit the vftable and a `??_GCThingPhysical` with the destructor inlinable; no such
   inlined copy exists in retail: the scan finds only two stores of 0x01244E84 (0x005296C0 ctor, 0x006A5D55 dtor) and two rel32 references
   to 0x006A5D50 (`call` 0x005297D3 from the ??_G, `jmp` 0x00838A23 from ~CThingGameObject). The linker kept the ctor TU's copy.
3. **The EQ copy lands pick-any; the definer link adds nothing** (`logs/evidence/deflink.txt`, `logs/evidence/link.txt`, VC7.1 3077 link.exe
   `/dll /noentry /nodefaultlib /force:unresolved`): `??_GCThingPhysical` is selection 2 (Any) in 0x005296B0 (28), 0x005297D0 (28) and
   0x006A5D50 (81); the two 28-byte copies are identical (`obj_005296b0_G.dis` = `obj_005297d0_G.dis`; symeq eecb1ef01d73). Link
   {0x005296B0, 0x006A5D50}: 0 LNK2005. {0x005296B0, 0x005297D0}: 1 LNK2005, `??0CThingPhysical@@QAE@K@Z`, the thin-row pattern (Option S).
   All three: the same 1 LNK2005; the dtor object adds none. slotderive (retail ??_7CThing 0x01239ABC / ??_7CThingPhysical 0x01244E84 /
   ??_7CThingNoise 0x01272EE4 on every unit object): one pair the table lacks, ??_7CThing slot 36 -> 0x004C7540, the same line as the kept
   ??_7CThingSoundEmitter slot 36 line; no other derived line.
4. **The NEQ copy is in DEBT.tsv.** Post-landing shadow (SELF_SYMBOLS + TABLE_CHANGES + the slot lines): pk_all on 0x006A5D50's object
   `NEQ ??_GCThingPhysical@@UAEPAXI@Z 81 v 28 at 005297d0, leaf n, reach n` (`logs/pk_post_006a5d50.txt`). At HEAD it is NOADDR. vtgate2: BAD
   on slot 0 only (`??_G bytes NEQ`); the 0x005296B0 / 0x005297D0 objects are GATE2 OK with slot 0 EQ (28).
0x00836A50 needs no record: its object's `??_GCThingSoundEmitter` is the 28-byte call form, identical to the 0x008367B0 / 0x00836C10 copies
(symeq 1975c3f335f4): VC7.1 does not inline ~CThingSoundEmitter there (retail's own TU holds 0x00836A50 and 0x00836C10 likewise).

## pk_all (FABLE_ROOT = the worktree, then the post shadow; `PK_head.tsv`, `PK_post.tsv`)
HEAD: 0x004C8310 NEQ 1 = `~list<CTCBase*>` 5 v 62 at 0x004CC220 (measured: HEAD's own 0x004C8310 object, orig/ compiled, has the same NEQ); 0x008385B0 NEQ 1 =
`??1CTCParamsPhysicsBase@@UAE@XZ` 5 v 7 at 0x0099A300 (tabled there by 0x0083B7F0; HEAD's 0x008385B0 object has the same NEQ plus a
`??_GCThingNoise` 30 v 28 NEQ that this port cures). Post: the same two plus the DEBT line. No new NEQ.

NF532-4 identity: none of the 13 new selfs is a self, a bound spelling or a `// Leaf:` at another address in the worktree.

## Headers (HEADERS/, unified diffs in logs/*.diff; hdrcheck2 `logs/hdrcheck2.txt`: default and every pre-existing macro `=same`)
- engine/CThing.h: `FABLE_RETAIL_CTHING_NOTHINGS` (BEH19/22 rebase, unchanged).  stlport/fable_containers.h: `FABLE_RETAIL_STLP_BITSET_CTOR` (same).
- engine/CThingNoise.h: new `FABLE_RETAIL_CTHINGNOISE_CONSTRUCTFROMPARAMS` (private ConstructFromParams, Ego_r + FableWin AAE). Create's
  declaration is reused from the existing `FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION`.
- engine/CTCNoise.h: new non-HEARING `FABLE_RETAIL_CTCNOISE_SETDISTANCECANBEHEARDFROM` (granted, beh23_rsN HEADER_REQUESTS 1).
- engine/CThingSoundEmitter.h: new `FABLE_RETAIL_CTHINGSOUNDEMITTER_OVERRIDES` (slots 19 / 21 / 27).
- Includer proof (ppid.py, direct + one header level, 4,471 files): 2 DIFF, both 0x0076CCE0 (row + test), and only in a `__FILE__` string
  inside an `if (0)` assert (the overlay's path for CThing.h; line 58 the same). No code differs.
None of these headers is in BRIEF_DEF19's set (the NUISystem headers).

## Table (TABLE_CHANGES.tsv: 3 add, 6 delete; SLOT_TABLE_CHANGES_ok.tsv: 3 slotscreen-kept `??_7CThingSoundEmitter` lines)
apply_table on a copy: 0 misses, multi-target 22 -> 22. The `??_E?$CIntelligentPointer@VCThingPhysical@@@@UAEPAXI@Z` line witnessed by
0x005296B0 stays (its object's vftable references it; not a call pair). Derived slot lines: slot 8 `?OnCreate@CThingSoundEmitter@@MAE_NXZ`
0x00836740, slot 21 `?RenderUpdate@CThingSoundEmitter@@UAE_NPBVCInterpolationInfo@@@Z` 0x00836AD0, slot 36
`?DrawPreparePrimitivesForRendering@CThing@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z` 0x004C7540; each target's manifest name agrees.
relabel.tsv: 0x00749800 `_global` / SetMember_dword0x44_00749800 -> CTCNoise / SetDistanceCanBeHeardFrom.

## EXPECTED_MOVES.tsv (trksim2: rows, SELF_SYMBOLS, TABLE_CHANGES, slot lines and relabel applied): 9 moves, all to agree_pdb
0x004C8310 and 0x004C9030 split_fixable; 0x004CD3E0, 0x005297D0, 0x00836780, 0x00836BD0, 0x00836C10 agree_unverified; 0x00749800
split_unknown; 0x013B8A20 agree_descriptive.

## T3
Closes nf310 line 1016 (0x004C8310: its last binders 0x004CD3E0 / 0x006A5D50 / 0x00836A50 land here; 0x00838740 landed in rsN) and nf310
line 1030 (0x00836A50). nf437 line 3093 (7 rows with row-written helper COMDATs): 0x008385B0's part is done (no `?GetComponents@CThing@@`
helper any more: GetTC of CThing.h `_GETTC_EXPANDED`); the line stays open for the other six rows.

## land_check
pre (claim copy): stops only on the claim line. No-claim copy: holds = the two nf310 lines this run ports (004C8310, 00836A50). The port copy
(`T3PORT=nf310`, logs/land_check_pre_port.log) PASSes: screen, holds, results (13), stale (orig/ = HEAD, head payload fresh, HEAD graded
and pk_all on all 13 HEAD objects).
