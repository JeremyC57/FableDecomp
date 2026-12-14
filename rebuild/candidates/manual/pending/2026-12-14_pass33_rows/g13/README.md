# Pass 33 rows, kit g13: 5 held rows cleared of LNK2005 (8 owners ported onto shared headers, one Option S thin row) (2026-12-14)

Staged and gated; nothing landed. Base: HEAD d4bcd276d5 (g05, g06, g07 landed). Gated by `land_check.sh` on a clean worktree at that
HEAD (log `logs/land_check.log`). No script from the Codex package was run.

## What this kit does
These rows were held because each object defines, as a pick-any COMDAT, a body that a landed owner defines strongly. That is a new
LNK2005 in the real link (`../RECONCILE.tsv`). The fix is route R-LNK2005-HEADER: the owner's definition moves onto a shared header,
and the owner emits it pick-any through an anonymous-namespace helper marked `Fidelity: scaffolding, not retail`, which names only its
own leaf (GOTCHAS nf86 / nf88; EXTRA_RULES 2026-11-20 and 2026-12-08 B12A 1).
- **Body from a shared header already (g05 form).** The owner takes the held row's whole prelude, comments dropped, so its copy is the
  held row's copy. The dynamic-initialised `TITLE_NAME` global is left out.
- **Body row-local in the Codex row.** The body moves into a **new** shared header that both the owner and the held row include, and
  the held row's local copy is replaced by that include. The new headers are add-only files, so no existing header's text or assert
  line changes and no landed includer is affected.

| Owner | Symbol it now emits pick-any | Body | Held row |
|---|---|---|---|
| 0x0042B040 | `??$GetDef@VCThingObjectDef@@@CDefinitionManager@@...` | held row's prelude (CDefinitionManager GetDef opt-ins) | 0x00590F0B |
| 0x005936C2 | `??$GetSubDef@VCAbilityDef@@@CDefClassBase@@...` | held row's prelude (`FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY`) | 0x00590F0B |
| 0x0042CD84 | `??0CDeletion@NUISystem@@QAE@ABV01@@Z` | held row's prelude (implicit copy constructor) | 0x00590F0B |
| 0x0042BED4 | `??0CDeletion@NUISystem@@QAE@XZ` | held row's prelude (implicit default constructor; see below) | 0x00590F0B |
| 0x008AAE20 | `??8CScriptThing@@QBE_NABV0@@Z` | new `engine/CScriptThingOperatorEq.h` | 0x00E01900 |
| 0x009482A0 | `?GetSeat@CAIStateGroup_GoToPub@@IAE_NPAVCThing@@PBVCCharString@@@Z` | new `engine/CAIStateGroupGoToPubGetSeat.h` | 0x0094AB00 |
| 0x00A73CF0 | `?GetNumberOfNavigationLineLevels@CPhysicsMesh@@QBEJXZ` | new `engine/CPhysicsMeshGetNumberOfNavigationLineLevels.h` | 0x00A74180 |
| 0x00A73E50 | `?GenerateLineListFromBaseline@CPhysicsMesh@@ABEXMAAV?$CArray@VC2DLineF@@@@AAV?$CArray@J@@@Z` | new `engine/CPhysicsMeshGenerateLineListFromBaseline.h` | 0x00A74180 |

Helper forms:
- Address-taking (nf86) for public members.
- A derived-class template, explicitly instantiated, for the protected GetSeat (the 0x0099B560 form).
- An explicit instantiation on the member pointer for the private GenerateLineListFromBaseline (EXTRA_RULES 2026-11-20, the 0x00A1A170
  form).
- Placement new at `inline_depth(0)` for the two constructors. In the held row's configuration CDeletion's default constructor is
  implicit, so the compiler defines it at its first use. A first helper at the command-line depth defines it (the body expands the list
  constructor, as retail's does: without it the copy is DIFFER(27v22)). The depth-0 helper then calls it out of line, which emits the
  COMDAT.

The owners' HEAD comment heads are kept, with a coordinator note and a full `// Leaf:` line. `FILES.tsv` replace lines carry the HEAD sha1
of each owner.

**Row-side removal does not work.** With the local operator== removed (declared only), 0x00E01900 grades DIFFER(2690v2697). Pass 33
RECONCILE already records the same for 0x00A74180 (442v472 / 440v472). The bodies must stay visible to the held rows.

**0x0122A2F0, an Option S thin row (no port).** Its leaf `_$E2` is the atexit destructor of PracticeAgainstApprentice's function-local
`static CCharString interaction("")`. Ego_r.pdb names it `` `CAIStateGroup_ApprenticeHero::PracticeAgainstApprentice'::`43'::`dynamic atexit
destructor for 'interaction'' ``, and FableWin.pdb gives the same name in scope `` `61' ``. The compiler emits it only from that
function's translation unit, so the row includes the landed owner 0x0092A3F0 with no code of its own: the Option S thin-row form of the
30 landed `_$E` includer rows such as 0x0122ABF0. Its LNK2005 (PracticeAgainstApprentice in 0x0092A3F0) was its own TU counted twice.
`OPTION_S.tsv` makes the row link drop the parent's definer object (one object per TU in link sets, OPTION_S_REVIEW). The
definers-alone link keeps it. The catalog name leaves the misleading lookup name `DynamicInit_013bb6a4` for
`` CAIStateGroup_ApprenticeHero::PracticeAgainstApprentice::`dynamic atexit destructor for 'interaction'' ``.

## Rows
| Row | Catalog name | Leaf | Codex source (edit) | Grade (strict) | Flags |
|---|---|---|---|---|---|
| 0x00590F0B | `CTCInventory::GetItemsListUIComponentPC` | `?GetItemsListUIComponentPC@CTCInventory@@QAEPAVCComponent@NUISystem@@PAV23@@Z` | `rows/00590f0b/00590f0b.cpp` (as is) | RELOCATION_MATCH PASS | - |
| 0x0094AB00 | `CAIStateGroup_GoToPub::Update` | `?Update@CAIStateGroup_GoToPub@@MAEXXZ` | `rows/0094ab00` (local GetSeat -> include) | RELOCATION_MATCH PASS | - |
| 0x00A74180 | `CPhysicsMesh::CalculateLayeredNavigationLineInfo` | `?CalculateLayeredNavigationLineInfo@CPhysicsMesh@@AAEXXZ` | `rows/00a74180` (two local bodies -> includes) | RELOCATION_MATCH PASS | /Gr |
| 0x00E01900 | `NScript::CQ_TraderEscortScript::MakeTraderComment` | `?MakeTraderComment@CQ_TraderEscortScript@NScript@@QAE_NABVCCharString@@ABVCScriptThing@@W4ETraderComment@12@@Z` | `rows/00e01900` (local operator== -> include) | RELOCATION_MATCH PASS | - |
| 0x0122A2F0 | see above | `_$E2` | `rows/0122a2f0` (comment: identity, Option S) | RELOCATION_MATCH PASS | - |

- 3 manifest names relabelled (`MANIFEST_RELABEL.tsv`), no new start, no extent gap. 0x00E01900 binds the protected
  `?NullString@CScriptThing@@1VCCharString@@A`. With g07 landed, that is the table's spelling: no move.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 13 / 13 (5 rows + 8 owners) MATCH or RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` in any staged file |
| pk_all `--leaf` | EQ 142, NOADDR 524, **NEQ 0 gained** (owners: 2 NEQ copies their HEAD objects already have) |
| vtgate2 | 5 objects, 5 GATE2 OK |
| Real VC7.1 link, rows | 5 row objects + 91 landed definers (owners at their new text; Option S parent dropped from the row link) v the definers alone: 8 v 8 LNK2005 lines, **0 new LNK2005 symbols** |
| Real VC7.1 link, owners | 8 new owner objects + 32 definers v the 8 HEAD owner objects + the same: 3 v 3 lines, **0 gained** |
| Tracker | 2 moves == `EXPECTED_MOVES.tsv` (0x0094AB00 `-` -> agree_pdb; 0x0122A2F0 `-` -> standin, the per-TU `_$E2` self, the convention of g04's `_$E4`); no address gains a spelling |
| Table | 7 adds, 0 misses |
| Booking | UNMATCHED_ROWS -5, UNMATCHED_NOW -5, RESERVED marked 5 |

Last line of a passing run: `P33_G13_GATES_PASS`.

Not in this kit (pass 33 RECONCILE named one owner for each, but the joint link found more):
- 0x00745840 needs three more ports: IsAwareOfThing 0x00643B3B, IsAwarenessOfThingDirect 0x00744430 and GetPItem 0x00A01B50.
- 0x009397E0 needs one more: SetAsPerformAction 0x00860130.

Both are in kit g14.
