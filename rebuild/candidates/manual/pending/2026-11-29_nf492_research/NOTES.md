# NF492 notes (2026-11-29): identity research only (no row edits, no locks, no compiles)

Read: BRIEF.md; BRIEF_NF_BATCH.md top section + rulings NF487..NF491; label_trust.py docstring; CLAUDE.md naming rules;
agentNF490/tools/research490.py (the heuristic itself) and agentNF490/NOTES.md step 6 (read-only). No file under the repo was written
(label_trust imported with `python3 -B` / dont_write_bytecode; no new `__pycache__`), no git, no locks, nothing compiled.

## The control (CONTROL.tsv, work/control_*.txt)
NF490's vote is `tools/heur490.py`: research490 part 2 copied unchanged (objof, the 6 nearest landed selves each side, hit counts).
The BOTH split it printed (EVEN / ROW_STRONGER / CLAIMER_STRONGER) is not in its tool. I rebuilt it as "stronger = at least twice";
that reproduces its printed labels. On today's self_symbols, 6 of its 32 hit counts differ slightly, because rows landed after it ran.
Its printed counts also contradict its own verdicts in places (00ac7030 NEIGHBOUR_CLAIMER with 0 / 0 hits; 00a63120 NEIGHBOUR_ROW 0 / 0).

- **Stratum A, absolute test:** landed selves in both PDB sets, placed by a per-object list, label_trust TRUSTED, and naming one
  retail address. Of 6,473 candidates, 400 were sampled. In 14 of 400 (3.5%) the true address gets zero hits from its own object.
  So "row hits 0" means something, but it does not tell you where the name lives.
- **Stratum B, comparative test:** truth is an RTTI label equal to the self, in both sets. Decoys are every other manifest address with
  the same catalog name, which is how the 32 rows' claimers arise. That gave 1,907 pairs.
  - **B5 (1 to 5 decoys, the 32 rows' shape; 313 names):** 226 right, 4 wrong, 83 undecided. That is 98.3% precision when it
    decides, covering 73%.
  - **6 or more decoys:** 172 right, 162 wrong, 1,260 undecided. This is a coin flip, mostly families of siblings in one object.
- **Verdict on the heuristic:** it can be trusted when it decides between different objects with few claimers. It cannot separate
  addresses in one object (all 11 of NF490's UNRESOLVED), and it says nothing about which of several claimers is right (see 0047cfd3).
- **New evidence, each run through the same control** (tools/ev492.py, callctl492.py, extctl492.py, ctl2_492.py):
  - **extent** (inside the core of g's object's anchors in retail): A 352 IN / 20 OUT / 28 NONE. In B5 pairs: 204 right, 0 wrong,
    92 both-in, 17 none.
  - **bracket** (between the nearest uniquely-named object neighbours, in Ego_r definition order): B5 pairs 230 right, 0 wrong,
    83 none. On A, 266 IN / 39 OUT / 43 DISORDER. Ego_r order is not always retail order, so OUT alone is weak; the pairwise
    use is what the 0 wrong rests on.
  - **donor-caller containment** (every trusted retail caller of X is a FableWin / Ego_r caller of g; FableWin through its
    incremental-link thunk): A 76 MATCH / 2 MISMATCH. One of the two MISMATCHes is 0x00800000, a round constant that the
    absolute scan picks up. B5 decoys: 0 MATCH, 85 MISMATCH. Coverage is low because most B pairs are virtual.
  - **Ego_r size equality:** only 29% EQ for true addresses, and it cannot separate byte-identical decoys. It is supporting
    evidence only. The skeleton similarity was not controlled and is used nowhere as a source.
- **Second control pass** (tools/ctl2_492.py, results in work/control_ext2.txt):
  - **bracket on same-object pairs only** (the 92 B5 pairs whose extent is BOTH_IN): 62 right, 0 wrong, 17 both-in, 13 none. The
    bracket separates siblings inside one object too.
  - **loose callers** (every named retail caller, catalog names included): A 141 MATCH / 15 PARTIAL / 18 MISMATCH / 226 none;
    B5 decoys 0 MATCH / 134 MISMATCH / 440 none. A full loose MATCH counts as a source as well: it never fired on a decoy, and
    it fires for about 81% of true addresses that have callers.
  - Stratum B truths are RTTI-labelled by construction and NOT label_trust-trusted: their catalog name sits on 2 or more
    addresses, which is how the decoys were drawn.
- **What the caller test validates:** given a name, which ADDRESS carries it. It does not pick a NAME for an address, because every
  callee of a caller passes. Where a loser's new name came from callers (00b50c60, 007df3d0, 0079dcb0, 00a67460, 00a66ed0), the
  line also rests on extent, bracket or body. Reloc-table bindings never count as a source: 4 of them are wrong (see Q1).
- **PROVEN here means:** both PDB sets, plus at least one controlled test that separates the addresses (extent pair, bracket pair or
  caller MATCH), or a direct body-to-PDB check (member displacement against struct_layouts_egor, copy direction), with no controlled
  test contradicting it. Every NAME_FIXES line has two such sources.

## Q1: the 32 rows (RESEARCH.tsv)
Decided per name, not per row: one owner among the row and all its claimers, or none. I added every other retail address already bound
to the name (reloc table + selves), which is how 0x0054A510 entered. All 32 rows are PROVEN:
- **Row owns the name (11):** 004167cd, 0049e350, 005826fa, 00697080, 0081e7b0, 009d5410, 009ea640, 00a61f40, 00a63120, 00a668e0,
  00a67420.
- **Another address owns it (19):** 0047cfd3 (owner 0054a510), 0047cfee / 006bf7b0 / 00b86a10 (00919a30), 0066c610 (00a23c40),
  006bb1e0 (006bb2c0), 007df3d0 (007e3010), 008e5f00 (008e5670), 008f5ee0 (006b74b0), 00997e90 (00997da0),
  009ea620 (009ea640), 00a66ed0 (00a668e0), 00aacfb0 (009897c0), 00ac7030 (007ea290), 00c1c620 / 01212487 (0049d8f0),
  00c1d7f0 / 00c1ea80 (0081e7b0), 00c44860 (007517b0).
- **None of the listed addresses (2):** 00c23df0, 00c242a0. GetNextCirclePoint lives at 0x0095A3D0, inside a boundary gap.
- **Against NF490:**
  - All 4 ROW_RIGHT and all 3 LEAN_ROW hold.
  - 13 of 14 LEAN_CLAIMER hold. 0047cfd3 is a loser, but its named claimer 0054a4f0 is GetMusicVolume; the owner is 0054a510,
    which NF490 never listed.
  - All 11 UNRESOLVED are now decided: 4 row, 5 claimer or other address, 2 none.
- **Same-object pairs, what separates them:**
  - 009ea620 / 009ea640: the copy direction (Front into Back v Back into Front, checked against the PDB layout and the Ego_r
    bodies) and the definition order. 009ea620 is CopyFrontBufferToBackBuffer.
  - 00a668e0 / 00a66ed0: the class. Callers CKeyboardDX::UpdateKeyEvents v CMouseDX::Update; objects lib_keyboard v lib_mouse.
    00a66ed0 is CMouse's. The bodies are identical in size.
  - 00997da0 / 00997e90: callers and order. 00997e90 is ParserReadPastSeparator.
  - 006bb1e0 / 006bb2c0: callers (10 of 10 named) and bracket. 006bb1e0 is LEAN IsDaySounds.
  - 005826fa / 005836d2: bracket and size. 005836d2 is LEAN IsLoadMenuReceivingInput.
  - 008e5670 / 008e5f00: callers (3 of 3) and bracket. 008e5f00 has no reference at all; its name was not found.
- **Range finding:** 14 of the losing addresses sit in 0x00C086C0..0x00C89C10. That is libpk / CODA, Lionhead's audio engine
  (docs/pipeline/LIBRARY_LINKING.md). Only 13 of its 2,887 manifest rows carry a Fable PDB name, and their callers are audio code.
  Those tiny accessors got game-class names by byte identity. Any game-class name on an address in that range is suspect.
- **Wrong reloc-table bindings, names in no PDB set:**
  - 006b74b0 as ?GetMemoryFootprint@CQuarterGrid@@QAEJXZ (it is CGameMap's)
  - 007df3d0 as ?IsUsable@CTCWallMountEffects@@QAE_NXZ (it is HasEffect)
  - 00b50c60 as ?Set@CShaderBankStateBlock@@QAEXPAVCEngineVideoOptionsDef@@@Z (it is CEngineWeatherRenderer::SetEffectQuality)
  - 00a668e0 as ...@CKeyboardDX@@QAEXXZ (it is CKeyboard's)
- **Retail layout shifts seen** (read from code, not from the PDB):
  - CUserProfileManager: the NewProfile block is 4 lower, fields past 0x48 are 8 lower.
  - CConsole: 8 lower.
  - CHeightMap: 4 lower.
  - Retail is a different build from Ego_r: same names, small layout drift.

## Q2 (R491-5, R491-7): both PROVEN
- **0x006BC4D0 owns SetMiniMapRegionExitTextOffsetX.** Extent IN region.obj, size 22 = 22, and directly before SetY 0x006BC4F0
  as in both donors; its caller CWorldMap::LoadFromFile is a donor caller.
  - 0x005CBF58 is an RB-tree iterator post-increment: unaligned, unreferenced, between PreIncrement 005cbf2e and a NUISystem
    component tree. Its exact name was not found; a best-guess name would need its own basis line.
- **0x004C7580 owns CThing::SetCurrentMapNumber.** Its 5 retail callers are exactly the 5 donor callers (3 trusted); extent IN,
  bracket IN, size 15 = 15. This confirms NF31.
  - 0x00C1BC00 is a libpk / CODA setter (catalog CRecordBuilder::Set20). Its name was not found.
  - The new NEQ pk copy at 0x00C1BC00 is consistent with it being a different function.

## Q3 (R489-4): the 5 `_x@N` / `_x` lines
I read the bytes in memory with capstone, linearly from each caller's start, and quoted none of them.
- **Own object in ecx, can take `self->Member(...)`:**
  - 0079e500 (CancelForCutscene). ecx is never written before the call: `this->StopSound(member)`.
  - 009fc540 (HandleFailedAllocation). Tail call with its own argument slot set to 0: `return UnloadNextResource(0)`.
  - 00880200 (a CTCPhysicsBase-family member). ecx is unchanged at the GetWorldMap call (the callee ignores ecx), then
    `.GetGroundSizeZAt(arg)`.
- **Not that shape:**
  - 008fda24 is a 5-byte tail jmp to ~CAIStateGroupBase, with ecx passed through. It is a destructor in the BuyFromSeller chain;
    the base call is implicit. Its identity is open: the two FableWin-only dtor candidates are named in RESEARCH.
  - 009a73b0 is a static __fastcall `delete p`, with p in ecx (not a `this`). Most likely
    ?DeleteData@?$CCountedPointer@VCProfileManager@@@@SIXPAX@Z (both sets; LEAN). Spell it as `delete static_cast<CProfileManager *>(p)`.
- **Landed rows** (read by address in build_candidates.ps1):
  - 0079e500 / 00880200 are members of stand-in classes (CSystemManager / CSpellContainerList), and 008fda24 / 009fc540 are
    free C functions. All four need a self retype before a `this` exists for `self->Member`: T3, not a generator change.
  - 009a73b0 is a free fastcall taking its pointer. It can take the delete expression now, without a self retype.
- objgate decides all of these. The `_x@N` stand-ins in 0079e500 / 00880200 only match because ecx stays live.

## Unresolved / follow-ups
- **No proven names** for 008f2c60, 0047cfee, 006bf7b0, 00b86a10, 007e5950, 0066c610, 009e9c60, 00c3eba0, 00b59760, 008e5f00,
  00aacfb0, 00ac7030, 00c1c620, 00c44860, 00c41530, 00c415a0, 00c1d7f0, 00c1ea80, 005cbf58, 00c1bc00, 008fda24. Their landed
  selves are wrong; most are libpk / CODA or look-alike accessors.
- **LEAN only:** 005836d2 IsLoadMenuReceivingInput (its caller is named in the catalog only); 006bb1e0 IsDaySounds (its caller
  disagrees with the donors); 0095a3c0 FireVenomShot; 0095a410 HasEnemyBeenKnockedDown; 009a73b0 DeleteData.
- **Boundary gap at 0x0095A3B0..0x0095A420:** four functions the manifest does not split (0x0095A3C0 / 3D0 / 3F0 / 410). A
  boundary fix comes before any row can carry GetNextCirclePoint / GetPreviousCirclePoint.
- **Out of scope:** 00beaa50 (label_other) and the 4 other_class_slot lines in NF490_RESEARCH were not asked.

## Tools (tools/, hand back to the toolkit if useful)
- lib492.py: loaders, a minimal PE reader, the raw E8 / E9 / absolute reference scan.
- heur490.py: NF490's vote, unchanged.
- ev492.py: extent, bracket, size, callers.
- control492.py, callctl492.py, extctl492.py, ctl2_492.py: the controls.
- research492.py: per-name evidence, written to work/research_detail.txt (no bytes).
- check492.py: tests an address=name hypothesis.
- alt492.py: inverse call graph (what is this address?).
- dis492.py: console-only disassembly; never redirect it into a hand-back file.
