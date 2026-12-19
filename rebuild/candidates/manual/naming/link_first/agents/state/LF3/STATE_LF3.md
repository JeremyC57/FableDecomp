# STATE_LF3 — LF3 link-first producer (group-1 collisions, retail ≥ 0x00900000). Stopped 2026-12-19 ~08:20 on the owner's order.
S=/tmp/claude-0/s/998039617953/scratchpad. Source `$S/p9_lf3.env` in every shell. Clone W=$S/wt_lf3; the tools reset it to origin/FullDecomp on
each build. Its .git is missing object 3d227cb5, so gc.auto=0; do not re-clone. Tools are listed in $S/p9_lf3/TOOLS_LF3.txt. The older notes
are in STATE_LF3.old.md (history only; this file supersedes them).
Kit dirs: $S/p9_lf3/kits/<KIT> (KIT.tsv, src/<addr>.cpp, HDRS.txt, META.json, RELABEL.tsv / MOVES_ADD.tsv / HAND_ADD.tsv). Outputs go to $S/codex_review/kits/<KIT>.
Resume a kit: `cd $S/p9_lf3; bash tools/run_kits.sh KIT` (one at a time, through the gate slot). Then check build.log for "lines left" and
OUT/LEFT.tsv before reading the gate result.

## Gated + sent to main (GATES_PASS; main committed / landed them)
- LF3_DATABANK_1: landed 783a93ab42.
- LF3_MESHLIST_1: passed at base 7db9e36a24 (00abc370 00abc420 00ac4080 00ac40a0).
- LF3_DEFVAL_1: passed at base 99dab91445 (00cdca40 00cdca50 00cdca60 00e1df50).
- LF3_LIST_1: passed at base 5c4aff3939 (list dtors 0090b7d0 00936910 009c6730 009c67d0 00a16cb0).
- LF3_GEVENT_1: landed 5eb63c3272 (009f16d0 009f16e0 009f1750 00a0d3b0 00a0d3c0).
- LF3_DELDATA_1: passed at base a37853013f, committed by main (00a99fd0 00a99fe0 00a9a000 00a9cb20 00a9cb50 00b94f90; CCountedPointer<T>::DeleteData).
- LF3_VEC_1: passed at base 49a5515c1c, committed by main (00af78d0 std::vector<CArray<long> >::~vector).

## In progress (not gated; every source probed; addresses in p7_inflight/LF3.txt). Next step for each: run_kits.sh <KIT>, then hand it to main.
### LF3_MISC_1 ($S/p9_lf3/kits/LF3_MISC_1)
- Rows: 009fd0f0 CGraphicDataBank::SetUnloadFrameDelay, 00b94a30 CEngineScene::FrameEnd. Caller lines: 00b948e0 ForEachUpdate and 00b91980
  ClearNonPersistent, both with owner 00b94a30. HDRS CEngineScene (FRAMEEND opt-in). RELABEL: 00b94a30.
- Status: the first gate (runC) failed step 6b because of 00bf2880; I cut 00bf2880 out (now TREEFILER_1). The rebuild was waiting in the gate
  slot when I stopped it, so it has not run.
### LF3_DATABANK_2 ($S/p9_lf3/kits/LF3_DATABANK_2)
- Rows: 00a5f0a0 CStreamingFontDataBank::GetFontInfo and 00a635d0 CFontDataBank::GetFontInfo (MATCH), plus caller 009e2b40
  CFontManager::ReleaseFont (RELOCATION_MATCH).
- The caller now uses the shared headers: the CFontDataBank / CStreamingFontDataBank FONTINFO opt-ins, the entry VIRTUAL_MODEL opt-ins, and
  CanUnload/Unload. CSymbolMap and CFontManager stay local, as at HEAD (the header policy flags only gains).
- MOVES_ADD.tsv: 00a5f0a0 / 00a635d0 split_unknown→split_fixable. HDRS empty (the FONTINFO opt-ins are at HEAD). The old local file is
  009e2b40.local.bak.
### LF3_TREEFILER_1 ($S/p9_lf3/kits/LF3_TREEFILER_1) (main approved; no rule 3, slot 18 released)
- Rows: home 00bf2880 ??0CEngineTreeFilerBase@@QAE@XZ (MATCH) and callers 00bca0d0, 00bca4d0, 00bca770, 00bcc5f0 (all RELOCATION_MATCH, as at
  HEAD).
- All five use engine/CEngineTreeFiler.h: existing opt-ins INLINES and PASS31_TREEFILER_CONSTRUCTOR (the ctor block is inside the INLINES
  #ifdef), plus the new hdr/CEngineTreeFiler.patch FABLE_RETAIL_CENGINETREEFILER_INITIALISE (main checked the name: FableWin 0x02EF00D0,
  Ego_d 0x017EF0A9).
- The local models are gone. 00bca770 / 00bcc5f0 had a CBase base whose implicit derived ctor emitted a differing pick-any ctor copy;
  retail calls 0x00BF2880 out of line.
- KIT: one self line with owners 00bf2880,00bca0d0,00bca4d0,00bca770,00bcc5f0. HAND_ADD identity lines for 00bca0d0 / 00bca4d0 (no
  spelling change). RELABEL: 00bf2880 (catalog NHeroInformationScreens::CBase).
- META says 5 rows; main asked that NOTES say the rows share one model, and they do.
- $S/p9_lf3/held/HELD_TREEFILER is the superseded first cut (history only).
### LF3_DDFIX_1 ($S/p9_lf3/kits/LF3_DDFIX_1) (main approved)
- Rows: DeleteData 00a110d0 (CContainmentVolume) and 00acf440 (C3DMeshFilePrimitiveChunk), plus caller retypes 00a2e9a0 (onto
  CContainmentVolume.h) and 00acd5a0 (onto the chunk headers). Probes: all RELOCATION_MATCH, and the copies are EQ.
- The first gate failed step 6b: respell_batch left the two callers out ("no kit pair is respelt", since their spellings do not change), so
  they were not staged.
- Fix written but not built: HAND_ADD.tsv identity lines for the DeleteData symbols (owners 00a2e9a0 / 00acd5a0, targets 00a110d0 /
  00acf440). Main agreed with the fix. RELABEL: 00a110d0.
### LF3_MESHVOL_1 ($S/p9_lf3/kits/LF3_MESHVOL_1)
- Rows: 00a2e700 / 00a2e730 C3DMeshVolume::PeekRoughProportionOfSphereContained / IsContainingPartOfSphere, plus callee self respells
  00a75340 / 00a754a0 (from CContainmentVolume_Methods stand-ins to the PDB CContainmentVolume::…). All 4 RELOCATION_MATCH.
- HDRS C3DMeshVolume and CContainmentVolume. The patch declares SPHERETESTS in both branches; the generated branch sits after MemoryPool,
  before SELFROWS. Pinned assert arguments are kept.
- 00a754a0 keeps calling the IsContaining template through its local _Methods view (binding unchanged).
- The first build (before the callee lines) failed OBJEQ_RENAME. The rebuild with the callee lines has not run.
### LF3_RENDER_2 ($S/p9_lf3/kits/LF3_RENDER_2) — replaces LF3_RENDER_1 and HELD_RENDER_codex (do not queue those)
- Forwarders: 00b31fe0, 00b31ff0, 00b32000 (CEnginePrimitiveRenderer::UpdateRepeatedStaticMesh / UpdateStaticMeshAlpha / UpdateRepeatedZSprite).
- Callers: 00bf9cc0, 00bfa8a0 (RelocateData).
- Callee self respells: 00b991d0 (Repeated…StaticMeshes::UpdateRepeatedStaticMesh), 00baa780 (Repeated…ZSprites::UpdateRepeatedZSprite) and
  00b9d650 (StaticMeshesBase::UpdateStaticMeshAlpha, was `S::M`; the catalog had CGameScriptInterface::SetGuildMasterMessages).
- Probes: 00b9d650 and 00baa780 MATCH; the rest RELOCATION_MATCH.
- HDRS: CEnginePrimitiveManagerStaticMeshesBase, CEnginePrimitiveRenderer, CEnginePrimitiveManagerRepeatedStaticMeshes,
  CEnginePrimitiveManagerRepeatedZSprites.
- RELABEL: 5 lines. Not built yet. Watch for: OBJEQ_RENAME (add caller lines if a binding is missed); the header policy on the local
  CEnginePrimitiveHandle (no shared header exists).

## Superseded kit dirs (history only)
kits/LF3_RENDER_1, kits/HELD_RENDER_codex (both merged into RENDER_2); held/HELD_TREEFILER (became TREEFILER_1).

## Holds, with attempts
- 0098ba10 DeleteData (kits/HELD_DELDATA_clash/RESIDUE.tsv): the caller-unit fix needs a CShaderResource header port. The header models 8
  of 0x3C bytes and has a private AAE ctor, while the landed 00a5d870 self uses QAE. Main agreed it is a header port for later.
- strmbase LIB tier (lib_holds.tsv): 00c8db60 @ilog2@4, 00c8f060 @ilog2@4, 00c9ec20 @ilog@4, 00caaac0 ??1CBaseFilter@@UAE@XZ,
  00cacb80 ??0CUnknown@@QAE@PBDPAUIUnknown@@@Z, 00cacc80 ??0CUnknown@@QAE@PBGPAUIUnknown@@@Z, 00cb01b0 ??1CAMEvent@@QAE@XZ,
  00cb1900 ?RemoveHeadI@CBaseList@@IAEPAXXZ. These are library code (DirectShow base classes); not mine to name.
- ??_G rows (vector/scalar deleting dtors): held per ruling 2.
- No-evidence STL template families (CRetailTreeIterator Increment/Decrement, Uninit_copy, __uninitialized_fill_n, erase@CRetailVector_pod8,
  Tree_Lbound, …): held as a family (ruling 2).
- 00f25ce0 vector<CArenaCreatureDef> dtor (try/arena1.cpp): the probe timed out repeatedly.
- 00a73ae0 / 00af7210 CArray<T> dtors: nothing is emitted without FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22; with it, the
  out-of-line jmp is DIFFER. Unsolved.
- 00a5ee40 / 00a632f0 Set@C{Streaming}FontBankStateBlock: the header declares Set, but State is an opaque array. Not attempted further.
- 00bddd50 (nested CQuadTreeElement) and 00cd3ef0 (ICF, two binders): skipped.
- 00e1e850 belongs to MC2 (MC2_ET_1); count it cleared when that lands.

## NAME_FIXES
None. No landed spelling was proven wrong outside my kits' own rows. No RETAIL BUG found.

## Only in my head until now
- respell_batch stages only owners that have a respelt pair. A caller retype with no spelling change needs a HAND_ADD identity line, or it
  is silently left out ("lines left" in build.log / OUT/LEFT.tsv). This is what broke DDFIX_1's first gate.
- An unpredicted tracker move to catalog_standin means the catalog name is a stand-in: add a RELABEL line. Other unpredicted moves go in
  MOVES_ADD.
- Background waiters: Bash run_in_background with tools/queue.sh PID works. Waiters built on `pgrep -f "<pattern>"` match their own
  command line and loop forever.
- The gate slot is shared by all lanes, and waits of 20+ minutes were common at stop time.
- open.tsv / openlist.py read the stale 6147f33c8e probe. For a fresh view, run naming_status.py --out $S/p9_lf3/ns (28 s; done at
  49a5515c1c). dup_head.tsv holds the Leaf-level duplicate selves ≥0x900000 at 49a5515c1c: 2,791 rows, 2,254 not paused; most are ??_G,
  _$E static initializers and STL families.
- Owner scope reminder: only naming work that blocks or breaks linking.
