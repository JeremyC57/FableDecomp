# C_ENGNAMES_1: 44 rows, engine functions called or defined under stand-in names take the names of the PDBs and of the class tables

Account C link-first kit, plan C4 (link_first/agents/C/plans/C4), groups A1_use_ready and A2_thin_dtor, with the homes and callers that make each name complete. Names only: every row's own function keeps its bytes. No shared header changes.

**Problem.** Deleting destructors stood in rows under made-up function names (`CNavQuadTree_scalar_deleting_destructor`, `ScalarDeletingDestructor`), so nothing in a link could reach them from a class table. Callers named landed functions with other words or other letters than the home.

**Fix.**
- **17 deleting destructors** are Option S thin rows (OPTION_S.tsv): comments and one include of the unit that stores the class table. The compiler generates the function there under its own name `??_G...`. Each stands in slot 0 of exactly one class table of Fable.exe, and the type descriptor of that table names the class.
- **10 units** get one or two declarations each, so that the generated function calls what retail calls. Nine sub-primitive units declare the class's `operator delete` (0x00BEB550). 0x00A7A760 declares the virtual destructor. The functions of these rows are unchanged.
- **One more unit**, 0x00A90900, changes by one line, so that no copy of a kit name disagrees with its home: it declares `virtual ~CTriangleList();` without a body. 0x00A97830 calls that destructor out of line in Fable.exe, and its home is 0x00A97850. Both PDBs mark the destructor as compiler-generated, so the declaration is an interim form and not what retail's source said; the final form (implicit, with 0x00A97850 as a pick-any home) is in LEFT.tsv. The row's own function is unchanged.
- **12 callers** take the landed name of a callee: 0x00A84FF0, 0x00AA8460, 0x00AE1030, 0x00AF86C0, 0x00AF8B00, 0x00B0C910, 0x00B48BE0, 0x00B49660, 0x00B6E260, 0x00B8D6C0, 0x00BAA380, 0x00BACBA0.
- **Homes and one more caller**, so that each name has one spelling:

| Row | Was | Is | Name in |
|---|---|---|---|
| 0x00A97850 | ~CCountedBufferPair_00a97850 | N3DPrimitive::CTriangleList::~CTriangleList | FableWin.pdb; called only by 0x00A97830 |
| 0x00ADF2A0 | public, pointer parameter | private AllocateArrays(CMovableResourceMemoryPool&) | Ego_r.pdb, FableWin.pdb |
| 0x00B8D0B0 | CEngineInternalPrimitiveBase::AddChildPrimitive | CEngineOcclusionManager::GetResult | Ego_r.pdb, FableWin.pdb; three callers use it on GPOcclusionManager |
| 0x00B49660 | CDynamicObjectHeap_56_16::Allocate | CDynamicObjectHeap<56,16>::Alloc(long) | FableWin.pdb |
| 0x00BE79D0 | calls GetQueryResult | calls GetResult | as its home |

**Names of the deleting destructors.** All but one are in at least one PDB name set, as `??_G` or as the `??_E` form of the same class. CSoundEmitterLH::CActiveSound (0x00AAC7F0) is in none; the type descriptor of its class table names it.

**Explicit specializations.** 0x00A84FF0, 0x00AA8460, 0x00B49660 and 0x00B8D6C0 name an STLport or engine template through an explicit specialization with the layout the function reads. Each is marked `Fidelity: scaffolding`. The local classes they replace stood there before. 0x00B8D0B0 and 0x00BAA380 take their class from the shared header, through opt-ins that exist already.

**Selection changes (step 7d).** 17 rows change from a strong definition to a pick-any one: 0x00A85E20, 0x00A97830, 0x00AA4150, 0x00AAC7F0, 0x00B3AB80, 0x00B9C150, 0x00B9C170, 0x00BA7BE0, 0x00BB17B0, 0x00BBBB60, 0x00BB6C20, 0x00BCC4F0, 0x00BD7CB0, 0x00BDBF20, 0x00BE2520, 0x00BF3490, 0x00BFC860. All are deleting destructors, which the compiler always makes pick-any. No other row changes.

**Leaf lines.** In six rows whose own name does not change only the `// Leaf:` comment does: 0x00A7A760 and 0x00A84FF0 get the full symbol in place of a short one, and 0x00AE1030, 0x00B8D6C0, 0x00BACBA0 and 0x00BAA380, which had no such line, get it.

**Copies.**
- PK_DEBT.tsv books four differing copies (three vector functions and one of CTriangleList's counted pointer vector) that the thin row 0x00A97830 takes over from its unit 0x00A90900. Its own function reaches none, and each is byte-equal to the copy the unit has today. The unit needs the cure, not the thin row. The build option --pk-debt is no longer used for any row, so the fault of the build tool that dropped such lines (repaired in c05424b47c) lost nothing here.
- 0x00BF3490 includes 0x00BF3380 (BuildNewBuffer, where retail makes the buffer with `new`; on the shared headers) and not 0x00BF3250, which the first gate run had. The local CVertexBufferWin32 of 0x00BF3250 only declares its destructor, so its `??_GCVertexBufferWin32` has 30 bytes where retail has 43.
- Four callers hold a differing copy that they have at HEAD too: 0x00AF8B00 the copy of CDynamicObjectHeap<116,529>::Alloc (home 0x00AF8C70), and 0x00AF86C0 that of CDynamicObjectHeap<156,2100>::Alloc (home 0x00AF8A10). Same length, another order of the free-list reads. The kit changes only the name of the callee in them (CreateMoreBlocks, public as in its home); 0x00AE1030 has one of `C4DVector::C4DVector()` (home 0x00987670), and 0x00B48BE0 one of the deleting destructor of CDynamicObjectHeap<12,16> (home 0x00B496B0); the kit does not touch these two. debt_changed.py reads all four as identical to the copy at HEAD.
- NOHOME_BOOK.tsv gives one name its address: `??_GCVertexBufferWin32` 0x009E2890, a landed row with that name in the Leaf line and no table line. The thin row 0x00BF3490 reaches the copy through a class table, and the copy equals retail.

**Tests.** The tests of the thin rows model the behaviour. Most stand as they were; where a test was one line that always passed (or, in 0x00B9C150, called the old stand-in), it is a behaviour model now. These models do not link the row's object: the bytes of a compiler-made function are shown by the leaf comparison. The tests of the respelt callers follow the names.

**Left.**
- 19 rows that the first versions had, because of the class tables (step 6). The object of a thin row holds all class tables of its unit, and the gate compares each slot with Fable.exe. The own functions of all 19 are right.
  - 14 thin rows whose unit has a table that is not right at HEAD either: 0x00AAC7D0, 0x00AC61F0, 0x00AF21E0, 0x00AF7B40, 0x00B2EE00, 0x00B4A480, 0x00B4A4A0, 0x00B6CAB0, 0x00B7EE60, 0x00BB6710, 0x00BCBE80, 0x00BCD7A0, 0x00BDAEC0, 0x00BDAF60. Causes: a slot whose landed row still has a stand-in name, a class model with too few or too many virtual functions, or the unit's own copy of a deleting destructor. They go into C_ENGNAMES_3.
  - 0x00AF7A90 (unit of 0x00AF7B40), 0x00BCBEA0 and 0x00BCD7C0 (homes whose only callers are 0x00BCBE80 and 0x00BCD7A0) go with them.
  - 0x00AA7370: three slots of its unit's tables have landed rows with stand-in names (0x00AA6A60, 0x00AA59C0, 0x00AA5B30). It follows B_CHUNKTABLES_1 of account B.
  - 0x00B83FA0: it is in C_COMP_1, in the same form.
- 0x00B8B600 (CEnginePrimitiveRenderUtil): the unit 0x00BB5040 holds a copy of this deleting destructor that calls the class's own destructor instead of 0x0099A300. The cure is one existing opt-in in 0x00BB5040. The opt-in in 0x00BB5040 goes into a later kit, after this one has landed. 0x00B8B600 itself will be built with the other rows of its source file (engine_billboard_generator.obj) as one unit, in another kit of account C.
- 0x00B29760 (CEngineLayerRenderer): no landed unit gives retail's function. 0x00B26360 holds copies of GetDef<CEngineDef> and GetDef<CEnvironmentDef> that differ from 0x00430096 and 0x00451354. In the constructor unit 0x00B29720 the class declares no destructor, so the generated function calls 0x0099A300 where retail calls 0x00B29780. In 0x00B29780 the destructor's body is visible and the compiler inlines it. The row keeps its present text and goes into the later kit.
- 0x00B37410 (CEnginePrimitiveRendererSharedData): neither landed unit gives retail's function. 0x00B36EC0, the class's destructor, holds a strong copy of the constructor that differs from its home 0x00B36CE0. In 0x00B36CE0 the class declares no destructor, so the generated function calls 0x0099A300 where retail calls 0x00B36EC0. The row keeps its present text and goes into the later kit.
- The two declarations that 0x00B29760 and 0x00B37410 need, in 0x00B29720 and 0x00B36CE0, came with account A's kit E1_OWNDTOR_1, after this kit was built. Both rows follow in a later kit.
- 0x00AF2360 (CParticleUpdateParamCallback<unsigned long, unsigned long>): the only landed unit that emits it, 0x00B0A060, also defines `??0CPSCBase` and `??0CPSCSplineBase`. Both differ from their homes 0x00AF2620 and 0x00B21530, and the second is a strong definition there, not a pick-any copy, so the ruling for unreached pick-any copies does not cover it. The row waits for the particle kit that repairs the constructor.
- 0x00A97850: the final form of ~CTriangleList, as said under Fix.
- 0x00BBA240: its unit 0x00BB8690 holds a differing copy of ~CEngineInternalPrimitiveParticleGroup that the thin row would call. The unit is in C's list C_IPRIM.
- 0x00BB1760: the landed row is compiled with `#pragma optimize("s")` and its section has alignment 1; the generated function has 16. The leaf comparison refuses the change because the retail address fits both.
- 0x00AD88C0: needs `/Gr`, the flag of its unit 0x00ACE600. Later kit.
- 0x00AE6C70: account B's plan for 0x00AE4EE0 uses this row's present record name.
- 0x00BFACC0: its callee 0x00B32FF0 and that one's callee 0x00BABA70 need their own names first.
- 0x00AF5380: it calls 0x00AF7CA0, whose name is `?Delete@CDecal@NParticleEngine@@UAEXXZ` (FableWin.pdb 0x02F19400, slot 0 of the class table 0x0129F4FC). The home 0x00AF7CA0 is held by account B and still has the name `CDecal_Delete`, so the caller alone would have split a name that agrees today. The row goes to B, together with its home.

**Tracker findings of the build.** The build predicts a state for every address and lists where the tracker of its run says something else. These five addresses remain:
- Two homes read catalog_standin where agree_pdb was predicted: 0x00A97850, 0x00B8D0B0. The tracker of the build does not see the kit's catalog edits, so it still reads the old module name. The pre-check applies CATALOG_EDITS.tsv first, and both move to agree_pdb there.
- Three addresses gain although no move was predicted. In each the second spelling came from a row of this kit and is gone now, so one name is left. They were added to EXPECTED_MOVES.tsv by hand after the two tracker records of each were compared: 0x00AF88F0 (caller 0x00AF86C0), 0x00AF8C00 (caller 0x00AF8B00), 0x00B49010 (caller 0x00B49660). They are agree_unverified: one name, but the PDBs do not list this member of the template.

**Checks.**
- Each row's own function: the masked bytes and the length were compared with Fable.exe, and the build compared it with the object of HEAD (LEAFEQ.tsv). All 44 are equal.
- Behaviour tests on the staged kit: 44 PASS (logs/kit_tests.log).
- Call targets: every reference in each row's own function (142) was compared with the address Fable.exe holds at that place, and none points elsewhere (kit/calltargets.py, logs/calltargets.log).
- Pre-check: logs/precheck.log. Steps 5 and 6b and the selection report, run on all rows before the gate: logs/step5_6b.log (the four callers' copies named under Copies, and those of the unit 0x00A90900, stand there as `HEAD debt, unchanged`). Full gate: logs/land_check.log.

**Not checked.** The game was not run. Other rows that hold copies of the same functions were not searched for more than the names of this kit (section Outside copies).

**Plan entries.** 47 entries of plan C4 are closed.

**Names this kit helps to close.** 0x0099A300 (CBaseClassNonCopyable's destructor): ten callers of the wrong spelling go, 0x00AAC7F0, 0x00B9C150, 0x00B9C170, 0x00BA7BE0, 0x00BB17B0, 0x00BB6C20, 0x00BBBB60, 0x00BCC4F0, 0x00BD7CB0 and 0x00BE2520. The other seven names of account A's list have no caller in this kit.

## Outside copies

Gate step 6b lists 20 landed objects outside the kit that already hold a copy of a new name (OUTSIDE_COPIES.txt). Ten copies are identical to their home. The other ten are not. They are the copies of HEAD, the kit changes none of them: before the kit the function of the home stood under a stand-in name, so these copies were alone; now each stands beside a right one. Compared with `comdat_cmp.py` (gate) and by disassembly; behaviour with `emu_valid.py --mut` on the objects of HEAD against Fable.exe: 90 runs each (12 for 0x00BE8E60), every block of home and copy ran, every deliberate mistake was found (4 of 4; heap constructor 1 of 1 and 10 of 10).

| Name | Row with the copy | Home | What differs | Used in its object | Behaviour | Line in link_order.txt, home / copy | Cure |
|---|---|---|---|---|---|---|---|
| `??_GCActiveSound@CSoundEmitterLH@@UAEPAXI@Z` | 0x00AAB850 | 0x00AAC7F0 | 30 bytes for 40: the string at +0x1c is not destroyed | yes, slot 0 of its class table | differs | 38770 / 38738, copy first | C_ENGCOPIES_1 |
| `??_GCEngineSubPrimitiveMeshBase@@UAEPAXI@Z` | 0x00B98B40 | 0x00B9C150 | 30 bytes for 28: calls `~CEngineSubPrimitiveMeshBase`, which no row defines, for 0x0099A300, and the global `operator delete` for the class's 0x00BEB550 | yes, slot 0 | differs | 42050 / 42046, copy first | C_ENGCOPIES_1 |
| `??_GCEngineSubPrimitiveWeatherMask@@UAEPAXI@Z` | 0x00BB6AB0 | 0x00BB6C20 | the same two calls | yes, slot 0 | differs | 42244 / 42241, copy first | C_ENGCOPIES_1 |
| `??_GCEngineSubPrimitiveDecal@@UAEPAXI@Z` | 0x00BBA340 | 0x00BBBB60 | the same two calls | yes, slot 0 | differs | 42274 / 42266, copy first | C_ENGCOPIES_1 |
| `??_GCEngineSubPrimitiveWeaponTrail@@UAEPAXI@Z` | 0x00BCC700 | 0x00BCC4F0 | the same two calls | yes, slot 0 | differs | 42468 / 42470, home first | C_ENGCOPIES_1 |
| `??_GCEngineSubPrimitive2DViewport@@UAEPAXI@Z` | 0x00BE1BA0 | 0x00BE2520 | 30 bytes for 28: the global `operator delete` for the class's 0x00BEB550; the destructor call is right | yes, slot 0 | differs when the object is freed (22 of 90 runs) | 42777 / 42761, copy first | C_ENGCOPIES_1 |
| `??0?$CDynamicObjectHeap@$0M@$0BA@@@QAE@_N@Z` | 0x00B496B0 | 0x00B48BE0 | 20 bytes for 84: only the base and the class table, no free list and no counters | no, unreferenced | differs | 41260 / 41259, copy first | C_ENGCOPIES_1 |
| the same | 0x012246E0 | 0x00B48BE0 | 84 bytes both: one `lea` of the free-list loop stands three instructions later | no, unreferenced | same | 41260 / 55055, home first | none needed |
| the same | 0x0122AD00 | 0x00B48BE0 | the same as in 0x012246E0 | no, unreferenced | same | 41260 / not in the list | none needed |
| `??_GCPatchTesselationEdgeStrip@@UAEPAXI@Z` | 0x00BE8E60 | 0x00BFC860 | 30 bytes both: calls `~CBaseClass` 0x0099A2E0 directly, the home goes through the class's own destructor 0x00BFC410 | yes, slot 0 | same | 43103 / 42835, copy first | none needed |

In the first six rows a class table reaches the copy, and in five of them the copy stands before its home, so a link takes the wrong one. That was so before the kit too, when no right one existed under the name. The seven rows whose copy behaves differently are claimed for the small kit C_ENGCOPIES_1, which follows directly. Its edit is the one that nine units get here: the class's `operator delete`, and the destructor left to the compiler.

## Landing

- Queue subject: land: 44 engine rows take the names of the PDBs and of the class tables
- Body: 17 deleting destructors come from the units that store their class tables, under the names the compiler gives them; 12 callers and five other rows use one name per address. The function of every row keeps its bytes. No shared header changes.
