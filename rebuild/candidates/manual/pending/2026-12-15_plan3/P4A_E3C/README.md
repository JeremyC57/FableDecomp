# PLAN4 kit P4A_E3C: 8 E3 member selves move onto their RTTI classes (10 tracker moves)

Staged and gated; nothing is landed. PLAN4 wave 3, agent A: the third E3 kit, the one the route rule (PLAN4 6.1) allowed after E3B's
28 %. Each row keeps its retail bytes; only the self moves from a row-local stand-in (a `...Methods` / `_Methods` subclass or a free
`extern "C"` forwarder) onto the virtual its class header already declares.

- Gated on origin tip 94738da0e7, which contains P4A_E3B's landing d16363aa54 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_E3C_GATES_PASS` (run 3).
- Run 1 stopped at step 4 (LEAF_MISMATCH, 0x0093B740): HEAD's source had no `// Leaf:` line, so the port's identity block, which was
  anchored on one, was not written. The port now carries the full Leaf and the identity note.
- Run 2 stopped at step 7d on 0x004E0A00: the port carried `#pragma optimize("s",on)` (copied from the landed CHeroCentreDef rows), which
  makes the COMDAT align 1 where HEAD's is 16; retail 0x004E0A00 is 16-aligned, so R1c does not accept it. The pragma is gone (HEAD's flags:
  no pragma, the bytes are the same 5-byte `jmp`).
- Run 3 passed.

**Tracker moves: 10** (8 rtti_identified -> agree_pdb, and 2 split_fixable -> agree_pdb: the two forwarder targets 0x004EAD07 and
0x009FC170, whose only stand-in binder spelling this kit replaces). EXPECTED_MOVES.tsv equals the tracker at step 8; the numbers come from a
tracker dry run (`logs/TRACKER_DRY.txt`). No address gains a spelling.

| tracker moves | count |
|---|---:|
| per kit (P4A_E3C) | 10 |

## Yield on the screened basis: 8 closed of 10 screened (80 %)
The coordinator fixed the screen at 10 before any build: the 8 header-declared candidates E3B left unopened, plus the two
CreateNewInstance factory probes. Every one was read and built once.

| kind | screened | closed | set aside (measured blocker) |
|---|---:|---:|---:|
| IsRunnable x4 (`...Methods` rows onto the class headers) | 4 | 4 | 0 |
| InitialiseSimulation 0x00BCFCB0 (`_Methods` row on the quarantined flat header) | 1 | 1 | 0 |
| Copy forwarders 0x004E0A00 / 0x004EAD02 | 2 | 2 | 0 |
| HandleFailedAllocation 0x009FC540 (free stand-in, target named first) | 1 | 1 | 0 |
| CreateNewInstance factory probes 0x00AB9CE0 / 0x00AA4CD0 | 2 | 0 | 2 |
| **total** | **10** | **8** | **2** |

- E3 to date on the screened basis: E3A 12 / 20 (60 %), E3B 19 / 68 (28 %), E3C 8 / 10 (80 %). E3C is over the 40 % threshold, so E3 does
  not park on this kit; the coordinator decides whether E3 continues (the factory family below is the next measured opening).
- **The factory probes (not built into the kit):** both ports are byte-EQ against HEAD (76 B and 108 B; the stand-in "factory" struct
  becomes the class's own const virtual `?CreateNewInstance@<Class>@@UBEPAVCChunkedFileChunk@@XZ`, and the factory's slot-10
  RegisterNewChunk is the chunk's own protected virtual InitNewInstance). The PAUSE_STATE guess (the object gains `??_7` / `??_G` / `??1` /
  STLport) is measured false: HEAD's object already defines `??_7<Class>` and reaches `??_E` / `??_G`; nothing is gained. The measured
  blocker is vtgate2: declaring the two virtuals lengthens the emitted `??_7` to slots 9 and 10, and slot 10 is 0x00AA8460, landed under the
  stand-in self `?InitNewInstance@CChunkedFileSuperChunk_Retail@@QBEPAUCChunkedFileChunk_Retail@@PAU2@@Z` where the Ego_r and FableWin name
  sets have `?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z`. Slot 10 reads BAD against that stand-in, so the
  verdict change is not improvement-only. Respelling 0x00AA8460 first (one E3-shape row, three sources spell CChunkedFileSuperChunk_Retail)
  should open the 18 CreateNewInstance factories in one kit (T3 nf422 already names 0x00AA8460 with 0x00AA76B0 / 0x00AA76C0, the
  GetAsSuperChunk stand-ins of slots 5 / 6). No T3 line is added: the family stays in the untried pool with this blocker.

## Rows (9 owners, in place; no source renamed; no shared header changed)
| row | new self (Ego_r + FableWin name sets) | was | header and opt-in | leaf |
|---|---|---|---|---|
| 0x009FC540 | `?HandleFailedAllocation@CResourceList@@UAE_NK@Z` | `_CResourceList_HandleFailedAllocation@4` | CResourceList.h, FABLE_RETAIL_CRESOURCELIST + _CRESOURCE_UNLOAD_NEXT_PASS33 | EQ 13 B, callee mapped |
| 0x004E0A00 | `?Copy@CHeroCentreDef@@UAEXPBVCDefClassBase@@@Z` | `_CHeroCentreDef_Copy` | CHeroCentreDef.h, _VIRTUAL_MODEL (as the landed GetSizeofClass / Alloc / Transfer) | EQ 5 B, callee mapped |
| 0x004EAD02 | `?Copy@CTavernGameShoveHaPennyDef@@UAEXPBVCDefClassBase@@@Z` | `_CTavernGameShoveHaPennyDef_Copy` | Option S thin row of 0x004EAD07 (the NF425 CTCNoiseDef::Copy pattern) | EQ 5 B, callee mapped |
| 0x004EAD07 (owner) | `??4CTavernGameShoveHaPennyDef@@QAEAAV0@ABV0@@Z` (unchanged; the bare Leaf completed) | same | row-local models (HDR_AS_HEAD); now also defines Copy | EQ 279 B |
| 0x00933310 | `?IsRunnable@CAIStateGroup_MinionGuardReactToBribe@@UAE_NXZ` | `?IsRunnable@CAIStateGroupMinionGuardReactToBribeMethods@@QAE_NXZ` | CAIStateGroup_MinionGuardReactToBribe.h, FABLE_RETAIL_GUARD_REACT_TO_BRIBE_PASS27; CAIStateGroupBase.h _AIACTIONS + _SPEECH | EQ 340 B, callee mapped |
| 0x0093B740 | `?IsRunnable@CAIStateGroup_SeekEnemy@@UAE_NXZ` | `?IsRunnable@CAIStateGroupSeekEnemyMethods@@QAE_NXZ` | CAIStateGroup_SeekEnemy.h, _VIRTUAL_MODEL | EQ 356 B |
| 0x009577E0 | `?IsRunnable@CAIStateGroupBehaviourBase@@UAE_NXZ` | `?IsRunnable@CBehaviourMethods@@QAE_NXZ` | CAIStateGroupBehaviourBase.h, FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE; CIntelligentPointer.h _ASSIGN_DIRECT | EQ 181 B |
| 0x00967650 | `?IsRunnable@CAIStateGroup_TavernServer@@MAE_NXZ` (protected) | `?IsRunnable@CAIStateGroupTavernServerMethods@@QAE_NXZ` | CAIStateGroup_TavernServer.h retail branch, _METHODS + _GETBAR + TAVERN_SERVER_REPLACE_PASS32 | EQ 322 B |
| 0x00BCFCB0 | `?InitialiseSimulation@CEngineInternalPrimitiveAnimatedMesh@@UAEXPBVC3DMeshInfo@@ABVC3DMesh2@@@Z` | `?InitialiseSimulation@CEngineInternalPrimitiveAnimatedMesh_Methods@@QAEXPBVC3DMeshInfo@@ABVC3DMesh2@@@Z` | the shared CEngineInternalPrimitiveAnimatedMesh.h (was `_quarantine/`), the landed 0x00BCEE20's define set | EQ 296 B |

Evidence and checks:
- **Identity:** each address sits in its class's retail vftable (rebuild/manifest/rtti-vtables-full.tsv; vftable and slot in each row's
  Identity note), the class header already declared the virtual, and the new spelling is in the Ego_r and FableWin name sets. The access
  letters are the PDBs' (TavernServer's IsRunnable is protected, `MAE`; the other three `UAE`).
- **The four IsRunnable rows** keep their bodies and their other local models (CThing / CAIBrain / pointer views; HDR_AS_HEAD for
  0x00933310, 0x0093B740, 0x00967650). The Methods struct's accessors become file-static helpers (`GetCreature`, brain at +0x04 by offset)
  and the members are read through the same pointer views, so no callee spelling changes except one: 0x00933310's 0x008FCF90 call is the
  base's protected `?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ` (Ego_r.pdb; already bound there from 0x009162F0), was
  the Methods stand-in `?GetPPlayerManager@CAIStateGroupMinionGuardReactToBribeMethods@@...`. 0x009577E0's slot-15 `CanRun` view is the
  header's IsRunnableLeaf (the base's 14 slots, then InitLeaf 14, IsRunnableLeaf 15).
- **0x00BCFCB0:** the shared header's retail branch makes CIVCountedPointeeBase polymorphic, so the row's local
  CEnginePrimitiveSimulationInfo::Release calls `Delete()` (slot 1, 0x0042D930) as a virtual instead of through a member-pointer read of
  `__vftable[1]`; the same bytes. The simulation pointer at +0x64 is read through the row's SimulationInfoPointer view. No EH.
- **0x004E0A00:** CHeroCentreDef adds no members to CSubDefClassBase (Ego_r sizeof 0x25), so the body calls `CDefClassBase::operator=`
  directly (the landed CGuildMasterDef::Copy 0x00454248 spelling). `*this = *static_cast<...>(other)` gives the same 5 bytes but also emits
  the implicit `??4CHeroCentreDef` / `??4CSubDefClassBase` COMDATs, which have no retail home.
- **0x004EAD02 / 0x004EAD07:** retail places the 5-byte `jmp` straight before the operator= it jumps to; the operator= row now defines Copy
  too (its local CTavernGameDef model gets the vptr: one virtual slot declared, `_body` 4 bytes shorter, every member offset unchanged), and
  0x004EAD02 includes that source (OPTION_S.tsv). The owner's operator= is EQ 279 B.
- **0x009FC540:** retail overwrites the argument slot with 0 and jumps to 0x009FC170, the landed `?UnloadNextResource@CResourceList@@QAE_NK@Z`
  (FABLE_RETAIL_CRESOURCE_UNLOAD_NEXT_PASS33 declares it): `return UnloadNextResource(0);`. The object gains no `??1` / `??_7CResourceList`.
- **Tests:** 0x009FC540's test now links the row object, stubs UnloadNextResource and checks the argument 0 and the returned result (pass
  pattern RB_9fc540_OK, unchanged). The other 8 tests are unchanged self-contained host tests (they reference no row symbol).
- **Includers:** none of the 9 row files is included anywhere outside the kit (include_gate); 0x004EAD07 is included by 0x004EAD02 (kit).
- **Pending overlap:** no pending kit names any of the rows. **Verbatim TU copies (R5):** none of the 9 owners has a copy.
- **for_B.tsv:** nothing new (no datum or STLport instance met; the CIntelligentPointer / vector views stay row-local and unrenamed).

## Tables
- reloc_bindings: 4 replaces, each the only line of its old spelling (step 3b: 0 residual binders, RESIDUAL_OK empty):
  - `_Helper_9fc540@4` -> `?UnloadNextResource@CResourceList@@QAE_NK@Z` at 0x009FC170 (witness 0x009FC540);
  - `_ForwardTarget_00431f10` -> `??4CDefClassBase@@QAEAAV0@ABV0@@Z` at 0x00431F10 (witness 0x004E0A00);
  - `_ForwardTarget_004ead07` -> `??4CTavernGameShoveHaPennyDef@@QAEAAV0@ABV0@@Z` at 0x004EAD07 (witness 0x004EAD02);
  - `?GetPPlayerManager@CAIStateGroupMinionGuardReactToBribeMethods@@QAEPAVCPlayerManager@@XZ` -> `?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ`
    at 0x008FCF90 (witness 0x00933310).
- self_symbols: 8 respelt (SELF_SYMBOLS.tsv, RELOCATION_MATCH): 4 replaced (0x004E0A00, 0x0093B740, 0x009577E0, 0x00BCFCB0) and 4 added
  for selves that had no line (0x004EAD02, 0x00933310, 0x00967650, 0x009FC540).
- Catalog / oracle / manifest: unchanged (the Module names were already the class names).

## Gates (`logs/land_check.log`, run 3)
- **1:** include_gate 10 paths, 1 includer line (0x004EAD02's include of 0x004EAD07, both in the kit), 0 not carried; 1e 0 gained
  warnings, 2 notes (HDR_GATE.txt: the Copy declaration added to 0x004EAD07's local CTavernGameDef / CTavernGameShoveHaPennyDef models,
  which have shared headers; notes, not stops). Step 2 flags bad 0.
- **3c:** self_symbols symbols at 2+ addresses 1,025 -> 1,025; 8 respelt selves, 0 descriptive lines left on an old spelling. Multi-target 44 -> 44.
- **3d:** 8 symbols leave the tables (the 8 old selves / stand-in callees); each has 0 landed definers or references, 0 uncleared.
  3b: 0 residual binders.
- **4:** 10 / 10 MATCH or RELOCATION_MATCH with PASS (strict headers and strict leaf; HDR_AS_HEAD for 0x00933310, 0x0093B740, 0x00967650,
  0x00BCFCB0, 0x004EAD07). 0x004EAD02 grades MATCH.
- **5:** pk_all EQ 12, NOADDR 53, **NEQ 0**; debt copies changed 0; 1 owner NEQ copy that its HEAD object also has, unchanged. No-home
  copies: 0 stopping, 3 listed, unreached (`logs/NOHOME_gained.txt`): 0x009577E0's inline `CIntelligentPointer<const CThing>` Get / Set /
  SetPointer from the shared header (the HEAD object listed the row-local GetPItem / SetPItem / Target instead).
- **6:** vtgate2: 3 objects with a vftable, 3 OK (the CIntelligentPointer instances), 0 VT_ACCEPT.
- **6b:** strong-definition 0 clashes, 0 HEAD debt. Definer census: 0 landed objects outside the kit define any of the 8 new selves;
  **OUTSIDE: 0 pre-existing outside copies.**
- **7d:** LEAFEQ PASS 9 / 9; 0x004EAD02 under R1c (head align 16, new align 1: retail 0x004EAD02 mod 16 = 2; grade MATCH = HEAD MATCH).
- **7b owner link:** kit LNK2005 / LNK1169 0, HEAD 0; gained 0.
- **8:** moves 10 == expected 10; 0 addresses gain a spelling. 8b: 0 T3 lines added.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0; listed 3; 3d uncleared 0.
- Multi-target and step 3c: 44 -> 44; 1,025 -> 1,025. LNK2005: 0 gained, 0 removed (kept apart from LNK1169: 0).

## T3
- Added: none (T3_ADD.tsv is empty; every built row closed, and the factory blocker is stated above for the next kit).
- To strike after landing (coordinator): `nf309 0x009FC170 port binder 009fc540: ... 009fc540:FREE ... _Helper_9fc540@4 forwarder stand-in`.
  This kit respells that binder (its self is the PDB member and its callee spelling is the target's leaf).
- Grep of every row address: nf287 0x0065E133 names 0x00967650 as a definer of the `CIntelligentPointerConstThing` stand-in class; it
  stays (the row keeps that pointer view). nf320 / nf321 / nf422 name 0x00AA8460 (the factory blocker above; nf422 also lists the
  GetAsSuperChunk stand-ins 0x00AA76B0 / 0x00AA76C0, slots 5 / 6 of the same vftables, which read BAD at HEAD too).

## Landing block
Queue subject: `land: E3 third kit, 8 member selves move onto their RTTI classes (IsRunnable x4, InitialiseSimulation, two def Copy forwarders, CResourceList::HandleFailedAllocation) (PLAN4 kit P4A_E3C)`

Body: 8 rows respelt in place onto the virtuals their class headers already declare (rtti_identified -> agree_pdb), plus the owner
0x004EAD07, which now also defines 0x004EAD02's Copy (Option S unit). 10 tracker moves: the 8, and the forwarder targets 0x004EAD07 /
0x009FC170 (split_fixable -> agree_pdb). No shared header changed and no source renamed. Four reloc_bindings replaces of one-binder
stand-in callee spellings. Yield 8 of 10 screened (80 %); the CreateNewInstance factories wait on 0x00AA8460's self.
