# NF504 items 3 and 4: the thunk follow-ups and the anchored file-static datums

All of this ran on the working tree after NF503's t1 / t2 commit (5967bc3463). The tracker copy is regenerated from the tree
(tracker/ns504.py). Every hash is the tree's own `naming_status.row_sha1` (tools/hash504.py). As a control, I recomputed all 55 hash-keyed
lines already in the tree (datum_witnesses 33, einit_thunks 7, einit_anchors 15) and got the same value for every one
(evidence/hash_control.txt).

## 3a: the other stand-in binders of the two converted datums (batch d1, 4 rows; tools/datum504.py)
The coordinator's census binder lists were used: 0x013D2E14 is bound from 0x00AEB6D0, 0x00AEB850 and 0x00AEB8C0, and 0x013CA7F8 from
0x009BD910.

- **Data route (R481-1).** The PDB types are header classes (`CCountedPointer<T>`), so each row declares the header's real type. No type
  pun is used.
  - 0x009BD910: `protected: static CCountedPointer<CFontBank> PFont;` goes into its existing local CMovieSubtitles model (R481-6,
    non-virtual). `*PFont` is the header's inline operator*.
  - The three 0x013D2E14 binders: `namespace NParticleEngine { extern CCountedPointer<CParticleEmitterDatabase> PEmitterDatabase; }`
    through engine/CCountedPointer.h and engine/CParticleEmitterDatabase.h, with the landed opt-in
    `FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE` (the landed 0x00AEB790 form). The stand-in CEmitterDatabasePointer and
    the global CParticleEmitterDatabase models go.
  - So GetEmitterTemplate now binds its PDB name `?GetEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QAEPAVCParticleEmitter@2@J_N@Z`.
    That answers nf298's conditional delete for 0x00AE89E0.
- **Test.** 0x009BD910's landed test links with the row and defined the stand-in global. It takes the same declaration edit (R490-3),
  defines `CMovieSubtitles::PFont`, and points its Data word at the fixture through a derived helper. Before the edit the new grade was
  LINK_FAIL; after it, PASS. The test is in batches/d1/tests/ and also in rows/009bd910_test.cpp for apply_rows.
- **Gates:**

| Gate | Result |
|---|---|
| vland HEAD = new | RELOCATION_MATCH PASS on all 4 rows, both sides |
| r449d strict | HEADER_POLICY on both sides (debt by class, RHP6-1) |
| objgate | the 0x013D2E14 rows are ALL_EQ (`.drectve` equal) under the renames: datum, GetEmitterTemplate, and the stand-in operator-> COMDAT renamed to the header's `??C?$CCountedPointer@...`. 0x009BD910 is NOT_EQ on exactly one ADDED pick-any COMDAT, `??D?$CCountedPointer@VCFontBank@@@@QBEAAVCFontBank@@XZ`. No retail address carries that name (NOADDR), and only `.debug$F` references it, not the leaf (RHP3-4 / RHP1-3). This is the one departure from ALL_EQ |
| name_gate | no worse |
| pk | 0x009BD910 copies go 7 -> 8 (the NOADDR ??D above), NEQ 1 -> 1. 0x00AEB6D0 has 3 NEQ on both sides: the HEAD CEmitterPointer / Insert duplicates the coordinator named, not added |
| callee (tools/rgate504.py) | differential PASS on all 4: every added pair is the target's PDB spelling. Absolute PASS: every new pair is SELF or HEAD DEBT, none new-bad |
| `??_7` / `??_G` definers | equal HEAD v new; the planted control flags |
| old-name census | NONE outside the unit (`g_pSubtitleFont`, `g_ParticleEmitterDatabase`, the stand-in GetEmitterTemplate). 0x00AEB600 still DECLARES the unused extern `g_ParticleEmitterDatabase` but binds nothing (its object has no reference) |
| definer link, 15 objects (the two owners 0x012244B0 / 0x01224080 and every row naming either datum's address) | duplicates 3 -> 3, all the 0x00AEB600 / 0x00AEB6D0 HEAD pair (0 added). The 3 stand-in unresolved names go. The planted copy of 0x00AEB790 adds 2 (its two strong definitions) |
| table lines (re-derived from the new objects) | 3 GONE -> 3 TABLE_CHANGES deletes. The new datum pairs are second witnesses of pairs the table already holds (00aebe20, 009bcef0), so they go to DATUM_WITNESSES (4 lines, R501-1). The 2 hidden binders (0x00AEB6D0, 0x00AEB8C0) get sidecar lines, not table adds |
| tracker | 0x013CA7F8 and 0x013D2E14 go split_fixable -> agree_pdb, which closes through the landed chain lines 0x0122A700 / 0x0122AB70 and their initializers 0x01224080 / 0x012244B0 (standin -> agree_std) |

- **Hold to clear:** 0x00AEB8C0 is named in nf298's T3 line (target 0x00AE89E0, unit column), so land_scripted would hold the 0x013D2E14
  unit. That line's reason is the conditional delete that this unit performs (R499-8: about form, not identity). Ruling R504-3.

## 3b: the 6 template-static thunks in the R503-2 form (batch tp, 12 rows; tools/thunk504.py = thunk503 plus row_sha1 hashes, TH503_TPL=1)
The owners are 0x0121A350, 0x0121DF10, 0x01224090, 0x01224160, 0x012241C0 and 0x01224230. The thunks are 0x01228B30, 0x01229190,
0x0122A740, 0x0122A830, 0x0122A900 and 0x0122A960. The owner's text is the landed 0x01229400 form: the template definition plus an
explicit instantiation.

| Gate | Result |
|---|---|
| vland HEAD = new | RELOCATION_MATCH PASS for owners and thin rows; strict leaf for both |
| r449d | RELOCATION_MATCH both sides |
| one `_$E1` / `_$E2` pair | PASS |
| `_$E1` objgate (R503-1) | PASS |
| `.drectve` | 6 / 6: the only delta is `+/include:<the datum's own PDB symbol>` (R503-2) |
| datum form | `.bss`, 8 bytes, the same characteristics and COMDAT selection 2 as 0x01229400's datum (compiled for the compare): 6 / 6 PASS |
| name_gate like for like | every gained symbol is a PDB name |
| function copies gained | `??0` / `??1` of `CCountedPointer<T>`: 10 NOADDR, 2 at an address and pk EQ (`??1...CFileInstaller` 0x009C60D0, `??1...CConsole` 0x009EE500) |
| absolute reloc_identity on `_$E2` | PASS |
| `??_7` definers | none on either side; the planted control flags |
| link | the pick-any datum cannot make LNK2005. As R503-2 allows, the one-TU-twice control is replaced by the DEF-once census: no landed source or test defines `CTBaseSingleton[NoDefaultAlloc]<X>::PClass` for these 6 X. The two rows with a generic template definition (0x01228CA0, 0x01229400) never name these X |
| definer link (owners + the 32 rows naming a datum address, CPlayerGui's 260 rows left to the text census) | duplicates 2 -> 2 (a CQuestManager pair inside the definer set, HEAD debt). 5 PClass names go from unresolved to resolved by their owner. The planted copy of the set member 0x009BCF70 adds 2, its two strong definitions (evidence/link_tp_plant.txt) |
| s_unit_check | OK on 6 / 6; the planted `_$E9` control FAILs on 6 / 6 |
| EINIT_EVIDENCE | 6 / 6 OK |
| catalog | 12 relabels to the exact PDB proc strings, `` `dynamic initializer for '<scope>::PClass'' `` (the form the coordinator gave NF503's t1 / t2) |

- **Tracker:** 0x0122A740 / 0x01224090 closed only until the hidden-binder census. 0x00404440 and 0x0042E3CE bind the stand-in
  `?Instance@?$CTBaseSingleton@VCFileInstaller@@@@2V?$CCountedPointer@VCFileInstaller@@@@A` at 0x013CA818 with no table line
  (batches/tp/evidence/hidden_binder_013ca818.txt, row text). batches/tp/HAND_TABLE_CHANGES.tsv adds it, the datum shows split_fixable, and the unit converts
  without closing (R504-10). The other 5 thunks convert
  but stay open, because their datums keep stand-in binders outside the unit: 0x013B8790 has 12, 0x013BA854 1, 0x013CAA28 2,
  0x013CAA40 2, 0x013CAA68 4 (F504-4).

## 3c: 0x01224070's stand-in catalog label (batch c1, catalog only, no row)
- The catalog changes `_static_init::g_CStatic_0122a6c0_0122a6c0` -> `` `dynamic initializer for 'CXMVPlayer::PlayerFont'' ``: the Ego_r
  and FableWin lib_xmv_player.obj proc string.
- self_symbols.tsv: leaf_given becomes `_$E1`.
- Its thunk 0x0122A6C0's landed label `` CXMVPlayer::`dynamic atexit destructor for 'PlayerFont'' `` is not the PDB string either, so it
  is relabelled in the same batch to `` `dynamic atexit destructor for 'CXMVPlayer::PlayerFont'' ``.
- The row texts are untouched, so the landed einit_thunks hash for 0x01224070 still matches.

## 4: the 17 "no PDB spelling" thunk holds against the 15 anchored initializers
- **The overlap is empty.** I read each anchored initializer's retail `push offset <thunk>`. The 15 register 0x01228FD9, 0x01228FE3,
  0x01228FED, 0x01229001, 0x0122900B, 0x01229015, 0x012293A0, 0x012293B0, 0x012293C0, 0x012293D0, 0x012299E0, 0x012299F0,
  0x0122ACD0, 0x0122ACE0 and 0x0122ACF0. None of these is among NF503's 17 DATUM_NO_PDB thunks.
- The 17 belong to initializers that are not anchored, so no thin row is handed back.
- The 15 anchored thunks are all stand-in `?GlobalMethodTailThunk_<addr>@@YIXXZ` rows: the 10-byte `mov ecx ; jmp ~CCharString` shape
  (F503-7). R502-7 keeps them open until they become `_$E2` thin rows of their anchored owners (F504-5).
- **The tracker rule patch** (tracker/anchor_thunk504.py applied to the tree's naming_status.py -> tracker/ns504p.py). A thunk self
  `_$E<n>` that binds no datum of its own closes (agree_std) when all of these hold:
  - it is an Option S thin row of its initializer (it #includes the owner's file);
  - the owner passed the einit_anchors.tsv admission in this run;
  - einit_thunks.tsv holds the (owner, thunk) line with the owner's current row_sha1.
- **Compares**, back to back on one tree (tracker/compare/):
  - `trkcmp_anchor_nopatch_v_patch.txt`: tree tracker v patched, no overlay: **0 moves**.
  - `trkcmp_anchor_plant_nopatch_v_patch.txt`: positive plant (overlay work/ovl_p4: 0x01228FD9 as a thin `_$E2` row of the anchored
    0x0121AB3F, plus its chain line): the unpatched tracker keeps it standin, and the patched one moves **exactly it, standin ->
    agree_std**.
  - `trkcmp_anchor_negative_control.txt`: negative plant (work/ovl_n4: 0x0122AA00 as a thin row of the non-anchored 0x01224290, plus a
    chain line), patched tracker v tree: **0 moves**. A thunk whose owner is not anchored stays open.
