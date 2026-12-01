# wfm2 pool 2: adversarial verification (V2, 2026-12-01)

Result: 4 confirmed ready (0x00A6CC10, 0x00AB4BB0, 0x00B4EF80, 0x00D89710), 0 blocked.
Three held rows spot-checked (0x00C0AF90, 0x00A79B30, 0x00E70460): the stated blockers are real.

## How it was run
- Own tools in `V2/work/tools/` (mk.py, run.sh, definer.py, owners.py, landed.sh, body.py, bodycmp.py, ctl.py, ctl.sh); own payloads,
  oracles and LANDVERIFY_WORK under `V2/work/`. Nothing written in P2 or the repo. No git. One compile job at a time, every grade under
  `timeout 900`. `$S/LANDING_IN_PROGRESS` did not exist before or after any grade.
- Oracle: read from the retail image. Length derived here, not taken from the finisher: UNMATCHED_ROWS length_estimate minus trailing
  CC. For all four the bytes up to the next 16-byte boundary are CC only and the last instruction is a return. My lengths equal the
  finisher's (1082, 1152, 1028, 960).
- Grades: stock `vland.py`, no `--land`, non-strict then strict (HEADERS / LEAF / RELOCS), flags taken from each row's `// Flags:`
  line. All four: `RELOCATION_MATCH PASS` in both modes, with no bracketed swept-flag variant and no WARN line in the strict log.
- pk_all on my strict object, first without `--addrs`, then with an `--addrs` file from my own definer scan (symbol the object
  defines -> the landed row whose `// Leaf:` / self_symbols line is that symbol).
- Definer: `llvm-readobj` selection of every external my object defines. Then the reverse direction: 27 landed rows compiled from HEAD
  here (`--recheck-landed`, all MATCH / RELOCATION_MATCH PASS): every owner of a copy, and the landed rows that already emit the same
  copy. Bodies compared as reloc-masked bytes plus relocation symbol names.
- name_gate run WITHOUT the finisher's DESCRIPTIVE.tsv and LOCAL_OK.tsv (S pointed into `V2/work/ngS`), with `--test`.
- Tests: the row body is compared as text with the test's pasted copy, and one negative control of my own per row (a token changed
  in the test's copy only, different from the finisher's controls) is graded.
- Static: `// Leaf:` of all four is in Ego_r and FableWin (exact string, 1 hit each) and is defined by my strict object. No `__asm` /
  `naked` / `_emit` / `volatile` / `#pragma` / forceinline in the text of any ready row; none of the first four in any ready test.
  (0x00A6CC10 is the first row to use the header opt-in `FABLE_RETAIL_PHYSICS_MESH_READER_ROOT_PASS30`, whose block in
  engine/C3DMeshFile.h carries a marked `#pragma auto_inline(off)` pair round GetRoot: the same lines landed 0x00A6D0E0 and
  0x00A6D670 carry row-locally.) No class,
  struct, union, enum, typedef or namespace body in any ready row. name_gate reports no SHARED_HEADER_AVAILABLE / LOCAL_CLASS /
  NOT_GENUINE / BAKED_* on any ready row or its test.
- Hand-back scan (P2 minus `work/`): 25 text files, no hex runs, no byte arrays, no oracle file, no binary file.
- None of the four is landed (no build_candidates.ps1 entry, no self_symbols line).

## The point the finisher's argument left open: pick-any copies beside NoDuplicates owners
The finisher clears the 2026-11-28 owner-link leads with "the copy is pick-any and reads EQ at the owner". V1 blocked 0x00881C90 on
that argument alone (RULES_DIGEST "Definer link: 0 new duplicates"), so each case was taken to the owner's HEAD object:

| row | copy | owner | owner selection at HEAD | landed rows that already emit the identical pick-any copy at HEAD |
|---|---|---|---|---|
| 00a6cc10 | `C3DMeshFile::GetRoot` const, 101 bytes | 0x00A32620 | NoDuplicates | 0x00A6D0E0, 0x00A6D670 (the two sibling mesh readers) |
| 00b4ef80 | `CMatrix4x4::PostMultiply`, 186 bytes | 0x00B507E0 | NoDuplicates | 0x00B4B8B0, 0x00B4D370 |
| 00d89710 | `CScriptThing::IsAlive`, 28 bytes | 0x004AB130 | NoDuplicates | 0x00F05A10 |

In all three the row's copy, the owner's body and the precedent's copy have the same masked bytes and the same relocation symbols,
and the precedent's selection is Any. So none of the three is a new duplicate pair: existing debt, as in V1's 0x00A1B5A0. Every other
copy with a same-named landed owner has a pick-any owner (table per row below). Copies whose address is owned under another spelling
(0x00CD4470, 0x00CD1FB1, 0x008AC5A0, 0x004038C0, 0x00405C10) share no symbol with the owner object, so they add no link duplicate.

Reading used: "0 new duplicates" is counted per symbol pair (a HEAD precedent means the pair is not new), which is V1's reading for
0x00A1B5A0. If the coordinator counts per emitter, each of the three rows adds one emitter to an existing pair.
The `// Pick-any:` booking rule (EXTRA_RULES 2026-11-24) covers a leaf-called copy that reads NEQ. All copies here read EQ, so no
note is required; the five precedent rows carry none either.

## Other checks
- `FABLE_HDR_OVERLAY` is empty in the lane environment: the grades ran on the repo headers alone.
- The two rewritten tests redefine `private` / `protected`; 245 landed tests under rebuild/tests do the same, and no rule bans it.
- Hand-back scan repeated for string-escaped bytes: none.

## Per row

### 0x00A6CC10 CPhysicsMesh::GetMeshDataFromFileData: CONFIRMED
- Grades reproduce with `/Gr /GS`. name_gate PASS: 19 OK, 1 DEBT (`___security_cookie`, already bound).
- Definer: 68 externals, the leaf NoDuplicates, 67 pick-any, 0 strong other than the leaf.
- pk: 8 EQ, 59 NOADDR with addresses given (7 EQ / 60 NOADDR without). Five leaf-referenced or reached copies, all EQ: GetRoot
  0x00A32620, both `_M_insert_overflow` 0x00A71550 / 0x0066E370, both `__uninitialized_copy` 0x00A6E350 / 0x0066DDF0. Also EQ:
  `CCountedPointer<const C3DMeshFilePrimitiveChunk>::operator=` 0x00A6EAE0 and `vector<C3DVector>::push_back` 0x0066E630.
- Owners: GetRoot is the NoDuplicates case above (precedent at HEAD). The other six owners are pick-any at HEAD, identical bodies.
- Names: FindFirstSubMesh / FindNextSubMesh are in Ego_r and FableWin, and they are the `// Leaf:` of the landed rows at 0x00A9B030
  and 0x00A9B0C0. The other spelling (GetFirstSubMesh / GetNextSubMesh) is in no PDB set and has one binder, landed 0x00A9B460. The
  row uses the proven name; the 1 -> 2 move closes with that binder's respell (finisher's F-M2P2-4). Not a blocker.
- Test: body text-identical to the row (32 lines, one occurrence), same define set plus `CHECK` and `private` / `protected`
  redefinitions (access only: the test's copy is its own symbol, the row object is not linked). Runs on the engine classes.
  My control (`SetC` without `+ index_offset`): RELOCATION_MATCH FAIL.

### 0x00AB4BB0 CMouseDX::GetNonExclusiveModeDeviceMouseEvent: CONFIRMED
- Grades reproduce with no flags. name_gate PASS: 12 OK, nothing else.
- Definer: 11 externals, the leaf NoDuplicates, 10 pick-any, 0 with a landed owner of the same symbol.
- pk: 7 NOADDR, all leafref n / reach n (accessors of CSystemManager, CDisplayManager, C2DBoxF, CCountedPointer).
- Test: body text-identical (105 lines), same define set; the four Win32 calls are redirected by macro after the includes. 13312
  cases on the real CMouseDX. My control (`PosY = mouse_x`): RELOCATION_MATCH FAIL.

### 0x00B4EF80 CEngineShadowRenderer::UpdateSpotLightShadowSpace: CONFIRMED
- Grades reproduce with `/d2inlT314` alone. Landed 0x00B4B8B0 and 0x00B4D370 carry `/d2inlT314` in build_candidates.ps1 (read here),
  so the flag is the class's existing one; 151 landed rows carry a `/d2inlT<N>` flag. The finisher's T313 / S174 probes were not re-run.
- name_gate PASS: 5 OK (all agree_pdb), nothing else.
- Definer: 17 externals, the leaf NoDuplicates, 16 pick-any.
- pk: 2 EQ, 10 NOADDR with PostMultiply's address given; no leafref / reach line. PostMultiply is the NoDuplicates case above
  (precedent at HEAD in the same class's rows).
- Test: body text-identical (27 lines), same define set plus `CHECK`, `private`, `protected`. My control (`2.0f *` dropped from the
  third argument of CalcLocalWorldToBaseShadowSpace): RELOCATION_MATCH FAIL.

### 0x00D89710 NScript::CQ_HeroSoulsNostroScript::DealWithCreatureGeneration: CONFIRMED
- Grades reproduce with `/d2inlT64`. The T56..T63 / T65 probes were not re-run; at T64 my object's `??_GCScriptThing` is 87 bytes and
  reads EQ at 0x004AB170, which is the claim that matters.
- name_gate PASS: 12 OK. Nine are open splits where the row uses the PDB spelling against landed stand-ins; no FAIL, no DEBT.
- Definer: 36 externals, the leaf NoDuplicates, 35 pick-any.
- pk: 9 EQ, 18 NOADDR. One leaf-referenced copy, `~CScriptThing` 0x004AA840, EQ.
- Owners: IsAlive is the NoDuplicates case above (precedent 0x00F05A10). `TRetVoid::Return`, `CTimer::CTimer`, `~CScriptThing`,
  `??_GCScriptThing` and `GetPos` have pick-any owners at HEAD, identical bodies.
- Test: body text-identical (38 lines), identical define set. My control (first loop `i < 7`): RELOCATION_MATCH FAIL.

## Held rows spot-checked (static only, not regraded)
- 0x00C0AF90: real. The Leaf's class `CUnprovenAudioChannelBank` is in none of the three PDB name sets and is carried by
  `rebuild/include/libpk/CUnprovenAudioChannelBank.h` and two landed rows (0x00C0B060, 0x01210EA7). The test prints
  `01210e95_TEST PASS`, not the row's own pattern. Correction to the finisher's count: reloc_bindings.tsv has seven symbols at
  0x0143BB14 (five identifiers, two of them in two type spellings), not six.
- 0x00A79B30: real. reloc_bindings.tsv binds 0x00A79B30 once, from landed 0x00A7A570, in the `U?$vector@_KU?$allocator` spelling;
  0x0129DCAC is bound as `g_QuadTreeLevelSizes` and eight landed sources use that name. Neither `LEVEL_SIZE` nor
  `g_QuadTreeLevelSizes` is in the three public-name files, as the finisher says; R-M2P2-2 is a real question.
- 0x00E70460: real. The test defines CScriptThing, TRetVoid, CPredicateBase and CIsThingAlive locally although all four have engine
  headers, and its pasted body still has the named `guard` reference where the row now has `SetPredicate(CIsThingAlive(Me));`.

## Not done
- The finisher's flag-boundary probes (T313, S174, T56..T65, no `/Gr`, no `/GS`) were not repeated.
- The copies pk reads NOADDR (no table line, no same-named landed owner) were not compared with anything; none is leaf-referenced.
- The three precedent searches found the first landed emitters; no census of every landed emitter was made.
