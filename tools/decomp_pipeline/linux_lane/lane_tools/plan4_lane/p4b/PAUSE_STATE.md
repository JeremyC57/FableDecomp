# Agent B (PLAN5 round 14): state at the pause (2026-12-17)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`; round-14 work in `$S/p4b/r14/`. Earlier notes: PAUSE_STATE_round13.md .. _round1.
Round-14 scripts: gate14.sh / dry14.sh / reset14.sh / dry_check14.sh (worktree wt_p4b14, removed at the pause; recreate with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b14 origin/FullDecomp`). Agents never commit or push (owner rule).

## This round: no kit built (context ran out during triage); measurements below are the state
P4B_R13A was landing (queue start 13:28). Base read: origin/FullDecomp 8d3de68206 (+ P4A_TR1 8a6abe1f2f landed after).

### Measured (r14/)
1. **The brief's "T from the callers" premise is false for the small D5 groups.** callers.py (retail E8/E9 scan of the one exec
   section .text): 121 of the 124 small-group addresses (Adopt 36, Assign@AutoTiny 26, Assign@CIVCP 16, ??4CIntelligentPointer 17,
   CIntelligentPointer<CVillageTaskBase> ctor 7, Dest_val / Attach / ip_equal / pair / find_if) have NO caller; no absolute pointer either.
   Only 0x0065E37E (6 calls from 0x00659EFC), 0x00788DA3 (1), 0x00946D80 (1) are called. rec.json spellings are `(self)` only.
   They are unreferenced COMDAT copies: the evidence is R13A's kind (FableWin module name set + count-equal per TU run).
2. **Adopt (36): all 36 retail bodies are byte-identical** (44 B, no relocations): the adopting `Reset(T*)` = Release(); Object = object.
   Name by TU (tu14.py anchors + run.py contiguous same-object run): `?Reset@?$CIVCountedPointer@V<T>@@@@QAEXPAV<T>@@@Z` in lib TUs,
   `CDefPointer<const T>::Reset` (QAEXPBV) in tc/thing TUs. Exact FableWin spellings: r14/resets.txt. Count-equal TU runs:
   - single-T CIV: 0x00ABFA70 CFilenames@C3DMeshMaterial, 0x00AC6240 CMapFilenames@C3DMeshFileEngineMaterialChunk, 0x00A433F0
     CData@CLipSyncDataBankEntry, 0x00A6AF40 CManagedTextureData, 0x00A94F70 CDeviceIndependent@CAnimatedBlock@N3DPrimitive,
     0x00AF19F0 CEmitterData@CParticleEmitterInfo@NParticleEngine;
   - multi-T CIV: animation_set 0x005E00D0 / 0x005E0130 (CAnimComponentMap ord 211 / CAnimComponentBase 230), lib_3d_animation_state
     0x00A3C900 / 0x00A3C990 (C3DAnimationStateBase 25 / C3DAnimationBlendState::CSharedData 37), lib_mesh_data_bank 0x00A29A90 /
     A29AE0 / A29B30 / A29B80 / A29CE0 = C3DMeshLODInfo / C3DMeshInfo::CMeshData / CPhysicsMesh / CPhysicsMeshInfo::CMeshData /
     C3DAnimationInfo::CAnimationData: module order, and agree_pdb CCountedPointer anchors bracket it exactly as the module lists them
     (0x00A299C0 Reset<C3DMesh2> < 4 IV copies < 0x00A29C50 Reset<C3DAnimation2> < 0x00A29CE0 < 0x00A29D20 Reset<CMeshDataBankEntry>),
     so 0x00A29CE0 is placed by anchors, the other 4 by module order. Each IV Reset is preceded by its Release copy (the
     ?Reset@AutoTinyCountedHandle stand-ins 0x00A29A30 / AC0 / B10 / B60 / CC0, 0x005E0110): same TU, same T, can join the kit.
   - CDefPointer: single 0x006B0F70 CPhysicsDef, 0x006CA6C0 CHeroTitleDef, 0x00732550 CSpotLightDef, 0x00781280 CFlammableDef,
     0x007A31D0 CSpecialAbilitiesLightningSpellDef; two-T tc_inventory_item 0x005D9E50/9FF0, thing_player_creature 0x006ADE10/E40.
     engine/CDefPointer.h only DECLARES Reset (line 61): needs a guarded header body = a header kit (ask the coordinator, count includers).
   - HOLD: `?` TU (0x0043EEC0, 0x005E8AD0, 0x0069C5C0, 0x006EF4C0, 0x00779B10, 0x009B1ED0, 0x009C9EE0, 0x009C9F40, 0x00B91480,
     0x00BA7CC0) and ui_manager 0x0041BCD0 / 0x0041BD20 (0 Reset names in the module).
3. **Probe (one build round, probe14.py + spec.tsv):** row = defines (CCHARSTRING, DEF_CLASS_BASE, CIVCOUNTEDPOINTEEBASE_CTOR,
   CIVCOUNTEDPOINTER, CIVCOUNTEDPOINTER_RESET_ADOPT + the T header's own macro) + `template void CIVCountedPointer<T>::Reset(T*);`.
   EQ to retail bytes (all 44 B): **0x00AC6240** (+FABLE_RETAIL_CCHUNKEDFILECHUNK/SUPERCHUNK/C3DMESHFILEENGINEMATERIALCHUNK) and
   **0x00A94F70** (+FABLE_RETAIL_C3DPRIMITIVE2_ANIMATEDBLOCKS, FABLE_RETAIL_CANIMATEDBLOCK_DATA). Compile errors (T not complete or not
   declared under the macro set tried): 0x00A6AF40, 0x005E0130, 0x00A3C900, 0x00A3C990, 0x00A29A90, 0x00A29B30, 0x00A29CE0 (C3DAnimationInfo.h
   static assert), 0x005E00D0 compile TIMEOUT 150 s (CAnimationEntry.h). No T definition in any header: CFilenames, CLipSyncDataBankEntry::CData,
   CEmitterData, C3DMeshInfo::CMeshData, CPhysicsMeshInfo::CMeshData (forward declarations only) -> header opt-ins or T3.
4. **0x01229B40: decisions_check LANE FAIL** (`assigned to C, decision from B`; 0x013BADD8 too, assign/c C1/C3). Not staged: LEFT; the
   brief's ruling section looks stale against PLAN5's lane files. Coordinator to re-route or move the address to assign/b.
5. **Assign groups (26 + 16): void-shaped** (`... pop edi ; pop esi ; ret 4`, no `mov eax,this`), so `??4...QAEAAV0@ABV0@@Z` cannot emit
   them. Before any build: grep the modules' decorated column for a void member taking a const reference; if none, a coordinator ruling
   (P4A_TR1's "PDB signature cannot reproduce the bytes" case).

## Exact next steps
1. Adopt kit (P4B_R14A) after P4B_R13A lands (placement_guesses.tsv then exists): fix the macro sets of the 7 failing Ts (read each T header's
   guards and a landed sibling row's define block, as done for 0x00AC6240 from row 0x00AC5770), add the Release partners of the placed TUs,
   then DECISIONS.tsv (single-T: empty basis, one-PDB evidence; multi-T: placement lines; decisions_check passed for the 6 single-T lines),
   respell_batch build with ORACLE_EDITS/CATALOG_EDITS name+Module lines and self-contained DefHandleModel-style tests (R13A pattern, gen13b.py).
   Expected yield about 9-15 rows; under 5 do not build alone.
2. CDefPointer Reset rows (9): header kit question to the coordinator (CDefPointer.h Reset body opt-in; includer count first).
3. Then brief items 2-5 unchanged (C6 by container class; 0x006F5C10; `_M_create_node`; parents-first 0x00ACA830 stays T3).
