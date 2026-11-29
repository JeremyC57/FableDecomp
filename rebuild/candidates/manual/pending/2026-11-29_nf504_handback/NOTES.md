# NF504 hand-back (2026-11-29): the letters pilot, two identity leads, the thunk follow-ups, the anchored thunks, the header-scope rows

**Status:** items 1 to 4 are done, and so is the coordinator's last item (the 6 HEADER_SCOPE rows).

**What can land, and on what:** five row batches (23 rows) plus the catalog-only batch c1. tp's 12 rows and c1 need no ruling;
tp's one hand table line is R495-2, with R504-10 as the confirm.

| Batch | Rows | Lands on |
|---|---:|---|
| tp | 12 (6 Option S units) | nothing further: R503-2 form |
| c1 | catalog only (2 labels, 1 self_symbols leaf) | nothing further |
| i1 | 2 | R504-2: identity. UNITS is now one unit per self, because land_scripted reads a foreign unit as a binder (line 137). The brief's "caller" premise was wrong |
| i2 | 1 | R504-5 (scoped census) and R504-6 (two sources) |
| d1 | 0x009BD910 | R504-4 (one NOADDR COMDAT) |
| d1 | the 0x013D2E14 unit (3 rows) | R504-3 (nf298's T3 unit column) |
| hs | 4 | R504-9: the coordinator's macro did not fit these rows (none includes the header), so I ran gen502's scope route instead. It lands only if R504-9 accepts that substitution |

**Tracker dry run** (tracker/compare/trkcmp_fin2.txt; the tree tracker against the same tracker with every batch applied, catalog lines
first, back to back on one tree): **13 moves**.
- **12 closes:**
  - split_fixable -> agree_pdb 8: 0x00E81A60, 0x00E81AD0, 0x00AED010, 0x00AED140, 0x00AED1E0, 0x00AED250, 0x013CA7F8, 0x013D2E14;
  - standin -> agree_std 4: 0x01224080, 0x0122A700, 0x012244B0, 0x0122AB70.
- - **The closes by ruling:** tp and c1 (no ruling) close 0 rows; R504-2 (i1) closes 0x00E81A60 / 0x00E81AD0; R504-9 (hs) the 4 hs rows;
  R504-4 (0x009BD910) closes 0x013CA7F8, 0x0122A700 and 0x01224080; R504-3 (the 0x013D2E14 unit) closes 0x013D2E14, 0x0122AB70 and
  0x012244B0. i2 (R504-5 / R504-6) closes none.
**1 split revealed by a table repair:** (expect a -1 here when tp lands) 0x013CA818 goes agree_pdb -> split_fixable.
  - The hidden-binder census found 0x00404440 and 0x0042E3CE binding the stand-in `?Instance@?$CTBaseSingleton@VCFileInstaller@@@@2V...@A`
    at that datum, with no table line. tp's HAND_TABLE_CHANGES adds it (R495-2: let the split show).
  - So the tp unit 0x01224090 / 0x0122A740 converts but no longer closes.
  - Ruling R504-10. trkcmp_fin.txt is the same run without the add line (14 moves, that unit closing).
- 0x00AF0710 is narrowed (3 -> 2 spellings; the wrong-T binder 0x00AEEF40 remains, F504-1).

## Ground rules followed
- **Repo:** read only, no git, no rm (naming_batch/clean.py only), nothing written outside this folder. No header edits.
- **Hand-back files:** no retail or donor bytes. lint499 found no hex runs in any batch.
- **Tools:** NF503's tools were copied and their paths and lock owner changed to agentNF504 / NF504.
- **Tracker:** tracker/ns504.py, regenerated from the tree with mkns502.py before each compare (it carries R503-6 row_sha1).
- **Hashes:** every hash goes through that row_sha1 (tools/hash504.py). Control: the 55 hash-keyed lines already in the tree are
  reproduced exactly.
- **Locks and prechecks:**
  - locks were taken only on rows I edited and graded, after each test passed its precheck in an earlier call. Census, link and pk
    compiles took no locks.
  - every source a GRADE compiled (HEAD and new rows, tests) had a clang precheck in an earlier call (evidence/prechecks/pre_*.log).
  - **Departure:** the census, tcensus and definer-link compiles (about 480 unchanged HEAD rows, no locks, objects only) had no
    separate precheck.
  - Freshness pass after the last tree moves: lint499 OK on all five batches; rgate504 on d1 against the live table PASS; i2's row
    and every edited row re-prechecked PASS (evidence/prechecks/pre_fresh.log); every orig/ equals the HEAD text that was graded; hex-run lint over
    the whole hand-back except work/ is clean, and so are the two cited overlays work/ovl_p4 / work/ovl_n4 (612 files, 0 runs). The other
    work/ files the docs cited are copied into evidence/ (prechecks/, hash_control.txt), batches/hs/evidence/ and batches/tp/evidence/.
  - **all NF504 locks are released** (land_scripted holds rows under a live lock).
- **Jobs:** one heavy job at a time, each checked with kill -0, every vland and link under timeout 900.

**Departures (RHP4-7):**
- the letters pilot ran on all 64 rows rather than a hand-picked 50 (LETTERS.md);
- d1 0x009BD910 objgate (one NOADDR pick-any COMDAT, R504-4);
- i2's census replaced by a type-scoped compiled census (R504-5);
- the tracker dry run is one combined run; the attribution per batch is listed in each batch section below.

**For the coordinator:**
- batches/d1/rows/009bd910_test.cpp (also in tests/) must land with its row (R490-3).
- DATUM_WITNESSES.tsv (10 new lines) and EINIT_THUNKS.tsv (6 new lines, with EINIT_EVIDENCE.tsv) are new oracle lines. No row had a line
  before, so none is a replacement.
- CATALOG.tsv: 20 relabels, each character for character in a PDB object list.

## Item 1 (LETTERS.md)
- **Pilot:** 0 of 64 land. Per-gate rates: prescreen 46 / 64, census 45, caller screen 30, generated selves 9, generated units 3, all
  gates 0 / 3. The causes are in LETTERS.md. Tools: letters504.py, lgen504.py, access504.py, gen504.py.
- **vptr count, 305 virtual-only rows:**
  - 180 already have a `virtual` member in the row's own class chain;
  - 56 have a +0 vptr stand-in (access499's VTBL / PAD rule);
  - 25 have a vptr-like field elsewhere in the chain;
  - 14 take the class from a shared header;
  - 26 have no vptr and no room;
  - 4 are unresolved.
- So 261 can be respells (R484-1); 40 are header or class jobs.

## Item 2a, batch i1: 0x00E81A60 is a second definer, not a caller
0x00E81A60 defines the same old `?CheckForFish@CFishCompOrganiser@@QAE_NXZ` as the s1 self 0x00E81AD0; at HEAD the link has 1 LNK4006.
Its own name is `?CheckForRod@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@AAE_NXZ`.

**Identity (R497-1):**
- object order: Ego_r register_scripts.obj 4517 CheckForRod < 4519 CheckForFish; FableWin 4843 < 4846; retail 0x00E81A60 < 0x00E81AD0.
  Sizes tie;
- bodies: RodDef / FishingRodsInGame against FishDef / FishTypesInGame;
- both names are in both PDB sets;
- the 0x00E80F10 binding corroborates only.

**The unit:**
- 0x00E81AD0 is NF503's generated s1 row;
- 0x00E81A60 is the same scope move, plus the member renamed CheckForRod and `private:` (A).

**Gates:**
- vland HEAD = new RELOCATION_MATCH PASS; strict HEADER_POLICY on both sides (debt);
- objgate ALL_EQ; name_gate 6 -> 6; old- and new-name census clean;
- pk 0 NEQ; callee differential and absolute PASS; definers equal, and the planted control flags;
- definer link with 0x00E80F10: duplicates 1 -> 0, both PDB names now resolved, planted copy +1;
- no table changes: the table already binds both PDB names from 0x00E80F10.

Tracker: both rows go to agree_pdb. Ruling R504-2.

## Item 2b, batch i2: 0x00AF0710 = `?DeleteData@?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@SIXPAX@Z`
**Identity:**
- FableWin Debug\particle_emitter.obj proc 96 (the decorated name);
- Ego_r Release\particle_emitter.obj proc 40 `CCountedPointer<NParticleEngine::CParticleSystem>::DeleteData`, at the object-order slot
  between DatabaseClone / SetUpdateParameters and CEnginePrimitiveParticleGroup's ctor, exactly as retail 0x00AF0650 / 0x00AF0610 ->
  0x00AF0710 -> 0x00AF08D0;
- NF503's fold: the bodies grade equal;
- CCountedPointer<CGuiVarTransferBase>::DeleteData is thing.obj in both PDBs and 8 v 11 bytes. Ruling R504-6.

**The row:** the explicit instantiation on engine/CParticleSystem.h (the 0x00AF5CD0 form). The header's own contract needs CCharString,
CPersistContext and CEmitterDatabaseSerialiseInfo declared first.

**Gates:**
- vland MATCH PASS on both sides; strict MATCH on both sides; objgate ALL_EQ; name_gate no worse;
- callee: 0 relocations;
- census (scoped): the old name is defined by 9 other stand-in selves and referenced by none; the new name has 2 pick-any copies
  (0x00AEF1F0, 0x00AEFAA0), both pk EQ at 0x00AF0710 (RHP5-9);
- definer link 0 -> 0, planted +1.

## Item 3 (THUNKS.md)
- **d1 (3a):** the 4 stand-in binders of 0x013CA7F8 / 0x013D2E14. Both datums close, and so do the chain rows of the two NF503 t2 units.
  - 0x00AEB8C0 sits in nf298's T3 unit column (R504-3).
- **tp (3b):** the 6 template-static units in the R503-2 form.
  - `.drectve` delta is only `/include:<datum>`;
  - the datum form equals 0x01229400's;
  - pk EQ / NOADDR on the gained copies;
  - the DEF-once census is clean;
  - 0x0122A740 / 0x01224090 close; the other 5 wait on outside stand-in binders (F504-4).
- **c1 (3c):** 0x01224070's catalog label, plus the same fix for its thunk 0x0122A6C0's non-PDB label.

## Item 4
- **The overlap is empty.** The 15 anchored initializers register 15 other thunks, all stand-in GlobalMethodTailThunk rows. So no thin
  row is handed back.
- **The tracker patch** (tracker/anchor_thunk504.py) with its compares:
  - no patch v patch: 0 moves;
  - positive plant: only 0x01228FD9 closes;
  - negative plant (owner not anchored): 0 moves.
- Ruling R504-7; follow-up F504-5.

## Last item (coordinator note): the 6 HEADER_SCOPE rows, batch hs (4 rows)
- **The macro does not apply.** None of the 6 rows includes engine/CParticleEmitter.h: each models CParticleEmitter locally. So
  `FABLE_RETAIL_CPARTICLEEMITTER_NPARTICLEENGINE_SCOPE` has nothing to act on. I ran them through gen502's scope route as is (R504-9).
- **Holds:**
  - 0x00AEDDC0: census TOO_MANY;
  - 0x00AEE940: the generated row fails clang (F504-6).
- **The 4 that land:** 0x00AED010, 0x00AED140, 0x00AED1E0 and 0x00AED250, each a self-only unit.
- **Gates:**
  - vland PASS; strict HEADER_POLICY on both sides; objgate ALL_EQ; name_gate; old- and new-name census clean;
  - pk 0 copies; callee differential and absolute PASS; definers equal, and the control flags;
  - definer link with the binders 0x00AEBC90 / 0x006E0FC0 / 0x006E05F0: 0 -> 0, the 4 PDB names now resolved, planted +1;
  - table lines reproduced;
  - 3 catalog relabels to `NParticleEngine::CParticleEmitter::<M>`.

## Tools (tools/, tracker/)
- **New:**
  - letters504.py (prescreen, vptr count);
  - lgen504.py (the letters generator with the caller edit wired);
  - access504.py (access499 + `--any-binder`, WIDE_WHY.tsv);
  - gen504.py (gen499 copy);
  - datum504.py (d1 rows and test);
  - thunk504.py (thunk503 + row_sha1 hashes);
  - hash504.py (the tree's row_sha1);
  - tpcheck504.py (the R503-2 `.drectve` / datum-form / gained-copy gates);
  - rgate504.py (callee differential + absolute, table re-derivation, definers + control);
  - tcensus504.sh (a census compile of an explicit row list + symbol hits);
  - deflink504.sh (the RHP8-6 definer link with a planted copy);
  - hsgen504.py (the macro route; it found no includers);
  - chain*_504.sh.
- **tracker/:** anchor_thunk504.py (the patch), ns504.py / ns504p.py, mkovl504.py (an overlay with catalog lines first and keyed
  replacements), trackdry504.sh, trackdry504_anchor.sh.

## Gotchas
- finalize491 (in gen499 / gen504 `finish`) MOVES held rows to `<b>_hold`, empties renames / selfren and RELEASES their locks. Back up
  the batch first if you plan to override a gate.
- link377 names objects by path parts, so a planted object needs a deep absolute path.
- A planted copy only flags when it duplicates a set member with a non-COMDAT strong definition.
- The landed thunk label for 0x0122A6C0 (`` CXMVPlayer::`dynamic atexit destructor for 'PlayerFont'' ``) is not the PDB proc string
  (`` `dynamic atexit destructor for 'CXMVPlayer::PlayerFont'' ``); c1 fixes it.
