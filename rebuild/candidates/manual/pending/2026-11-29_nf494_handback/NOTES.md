# NF494 notes (2026-11-29): NF493 follow-up units and the Codex binder rows

## Setup
- NF493's tools copied to tools/ (`agentNF493` -> `agentNF494`, lock owner NF494). Own symbol cache (work/symcache, built fresh).
- Changed tools: ref_scan491.py runs its census vland in chunks of 20 rows, each under its own `timeout 900` (was one 3600 s call),
  each chunk in work/rs_<tag>/wd_<k>; newname491.py globs those dirs; edit493.py takes an optional exact occurrence count;
  linkv494.py = linkv481 + two allowances that are printed in the verdict (SWAP: an old name that is another rename's new name and is
  bound only by that row; CODEFINER: an old name left defined only by a listed definer object outside the batch).
- New tools: facts494.py (catalog / self / table facts per address), tools/nf492/check492.py (NF492's controlled identity test, run
  read-only), tools/c31w/ (C31W's Codex-row tools repathed; mkspec.py takes units as `<batch>:<addr>` from the naming chain run dirs).
- Wine warmed with a no-op call before the first compile (the winedevice gotcha); no first-row timeout.

## Batch b1 (10 rows / 5 units, all ACCEPT)
Gates: vland HEAD = new (MATCH / RELOCATION_MATCH, tests PASS, tests unedited standalone models); objgate ALL_EQ 10 (`.drectve` equal);
r449d strict HP -> HP 7, PASS -> PASS 2, HP -> PASS 1 (00ac7030); name_gate NO_WORSE 10; pk OK (0 NEQ); /FORCE link with the two
co-definers 009f2dc0 / 00a67410: duplicates 3 -> 2, new unresolved 0, 8 / 8 new names defined (linkv494 PASS, one CODEFINER allowance);
census of the 9 old spellings NONE outside the units except ?DoUnlock@CVertexBufferWin32@@QAEXXZ (its two held co-definers, no caller);
new-name census clean (the one CONFLICT is the in-unit swap 005836d2 -> IsLoad / 005826fa -> IsQuit).
- **Unit 005826fa (R493-2):** 005836d2 -> ?IsLoadMenuReceivingInput@CTCInventory@@QBE_NXZ (registered best guess, DESCRIPTIVE.tsv);
  005826fa -> QBE (const). The census found a third member: **00689df0** CInputProcessInventory::ProcessInput binds 0x005836D2 as
  IsQuit QBE (retail calls 0x005836D2); it is respelled to IsLoad. 005826fa's local vector accessor is emitted as an unreferenced COMDAT
  and remangles `??ACComponentVector@@QAEAAPAUCUIComponent@@K@Z` -> `...@@QBEABQAUCUIComponent@@K@Z` (local stand-in, no table line, no
  PDB name; listed per R480-5; objgate ALL_EQ under that rename: evidence/objgate_with_helper_rename.txt).
- **Unit 00a67420 (R493-6):** ReleaseVolume IAE, and 00a67770's inline copy takes the same access. 00a67770's own self was also wrong:
  -> ?InitialiseFromVolumeTextureMipmap@CVolume@@QAEXPAUIDirect3DVolume9@@@Z (both sets, extent + bracket IN lib_volume, both retail
  callers donor callers; the table already bound it from 0x00A67DA0). That is the "self port" the nf296 line named, so the line can
  close with `--release-t3 nf296`. Both nf296 lines (0x00A67770, 0x0079DCB0) are single-address lines. 00a67770's ReleaseVolume has no
  relocation (inlined; its pick-any copy is DEFINED, pk EQ, the LNK4006 v 00a67420 is the HEAD duplicate renamed): xrcheck line
  annotated (raw in xrcheck_raw.txt).
- **Unit 00a63120 (vfptr, R488-2):** DoUnlock EAE; the unused +0 pad became the vfptr, m_pInterface stays +4, sizeof 8. It lands
  alone: 009f2dc0 / 00a67410 are co-definers of the old spelling, not callers, and both are held (R493-1, below).
- **Unit 00a23c40:** HasPhysicsMesh QBE (R493-4 shape b; `!= -1` gave equal bytes), loser 0066c610 -> ?IsValid@CRegionMinimap@@QBE_NXZ,
  its caller 00829d90 respelled from the stand-in IsLoaded (table replace line).
- **Unit 00ac7030:** loser of IsZTargetable -> ?IsDegenerate@COptimisedFace@QuadricOptimiserInternals@@QBE_NXZ (both sets, extent +
  bracket IN, size 26 = 26, body = VertexIndices any equal). Its owner 007ea290 is held.

## Batch b2 (2 binder units, ACCEPT) + the Codex rows
- **00a198c0** (binder of Codex row 0x00A19430): the datum 0x01397130 respelled to the anonymous-namespace form (Ego_d: the dynamic
  initializer is in `anonymous namespace'; the landed 00a1ad40 / 00a1e110 and the Codex row spell it so). The `?A0x` hash is
  build-path dependent (lane: 76ab846f; name_gate's own compile path gives another, which is why its 8 -> 8 line still prints a
  split: the tracker merges ?A0x tags). name_gate was rerun on a sandbox root with the table line replaced (NG_ROOT): NO_WORSE; on the
  HEAD table it is WORSE only because the old table line is the row's own (namegate_summary_headtable.tsv). xrcheck: +4 / +8 are the
  vector's Y / Z, as at HEAD (annotated).
- **008508b0** (binder of Codex row 0x00850A80): self -> private, pointers to const (ABE / PBV, both sets; the header already declares
  it); objgate ALL_EQ, strict HP -> HP, name_gate NO_WORSE, census NONE (no other caller).
- **Codex rows** (C31W's tools repathed into tools/c31w; pkg sources read only, Python on them with -I; never ran pkg scripts):
  - **0x00A19430 LAND** (land/payload.json, land/oracle.tsv without bytes, land/CATALOG.tsv): RELOCATION_MATCH PASS with strict headers,
    rowcheck graded == leaf, pk_all 0 NEQ, no vftable, no strong duplicate; /FORCE link of row + units + the landed definers: 0 added;
    purity genuine (crawl/purity.py through purity_why.py: batches/b2/evidence/codex/purity.txt); tracker dry run (row + b2 units, trk_sandbox patched so a unit's new self reaches
    self_symbols): 0 new splits, 4 changed (008508b0 agree_unverified -> agree_pdb, 00a19430 new agree_pdb, 00a47100, 01397130
    agree_descriptive -> agree_unverified), REPO_STABLE. Land it with b2.
  - **0x00850A80 HOLD:** grades and pk pass, purity grade retail_asm (valid GFFloatToLongCeil evidence line), but the link adds 3 LNK4006 (its pick-any template instances v strong landed owners
    0x0042AF3C / 0x006D3EF0 / 0x005DA300; GOTCHA nf135) and Codex's open check stands (RULINGS_NEEDED Q3). Definer 0x00434740 is
    HP1-locked and was not compiled. Its binder unit (008508b0) is independent and lands in b2.
  - **0x009F57A0:** not started (7 splits).

## Holds (STATUS.tsv has every address)
- R493-1 (pick-any copies of the new name; header-port agent): 009f2dc0 (CSurface.h, 4 definers), 00a67410 (3 local inline models),
  0049d8f0 (CWorld.h:629, 3 definers + 0049f3f0's local public copy), 007ea290 (CTCTargeted.h, 3 definers).
- Header edits: 0079dcb0 (CTCPhysicalShieldSpell.h retail branch lacks IsShieldActive; a local model of the header class is r449d),
  00919a30 (CAIStateGroup_BuyFromSeller.h defines BoughtSomething inline public; PDB private).
- libpk losers with stand-in callees: 0081e7b0 + 00c1d7f0 (GetSubMemA/B@CMap), 00c1c620 + 01212487 (Refresh@CWorld): RULINGS_NEEDED.
- Not reached: 009f57a0 (7 splits), the access-only wave (context).

## Housekeeping
- No git, nothing written under /home/user/FableDecomp, no header changes, no __asm. Removal only through clean.py (b1_hold after the
  fold-back). One heavy job at a time; PIDs all mine; nothing killed.
- finalize491 first held the 00a67420 unit on the 00a67770 xrcheck line and released both locks; folded back, re-locked and
  re-prechecked (work/pre_b1.log), then ACCEPT 10.
- Locks: b1 (10) and b2 (2) rows stay locked as NF494 for the landing; 00a19430 / 00850a80 locked for the Codex grade.

## Identity evidence
- batches/b1/evidence/identity_check492.txt: check492 (NF492's controlled tests) for 005836d2, 00a67770, 0066c610, 00ac7030, 00a63120,
  009f2dc0, 00a67410 (no bytes). engine/CVertexBufferWin32.h declares DoUnlock private virtual (slot 2): the header agrees with EAE.

## For the coordinator
- Ruling gates per unit: Q2 gates 00a63120 only; Q4 gates the 00a23c40 unit (00a23c40 + 0066c610 + 00829d90); Q5 gates the 005826fa
  unit (005836d2 + 005826fa + 00689df0). Each unit can be held alone.
- `--release-t3 nf296` applies to 00a67770 only (its line's reason is answered); the 0x0079DCB0 nf296 line stays (held).
- b2 TABLE_CHANGES carries the lane-path anonymous-namespace hash ?A0x76ab846f: substitute the hash the landing compile records.
- 00689df0 has no self_symbols.tsv line at HEAD (SELF_SYMBOLS.tsv gives its graded symbol).
- 0x00A19430 lands only together with b2 (its binder 00a198c0).
- descriptive_names.tsv: add 005836d2 / 0066c610 (DESCRIPTIVE.tsv) and replace the 01397130 global line (DESCRIPTIVE.tsv, last line).
