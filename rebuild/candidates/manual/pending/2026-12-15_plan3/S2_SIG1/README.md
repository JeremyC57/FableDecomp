# Plan 3 kit S2_SIG1: twenty-eight signature lines take their PDB spellings on the models the rows already carry

Staged and gated; nothing landed. N2 round 15, kind `signature` of the cheap pool (`triage/s2_open_cheap.tsv`, 93 lines across
S2_08..S2_46): every line that closed in one build round on the row's existing model. Built with `naming_batch/respell_batch.py`
(prep, hand edits, `build --hand HAND`), gated by the shared kit gate (stub `land_check.sh`).
- 28 landed rows change, all at or above 0x00840000 (24 self respells, 4 binder-only rows). No header, test, catalog or label change.
- `reloc_bindings.tsv`: 7 deletes, 3 adds (TABLE_CHANGES.tsv). `self_symbols.tsv`: 24 replaced (in place).
- No excl10 / K04-K07 / CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address. No other pending kit's FILES.tsv names these rows. No staged `__asm` text.
- Gated on origin/FullDecomp 7c4b0e659b (`logs/GATED_AT.txt`). The run ends with `KIT_S2_SIG1_GATES_PASS` (`logs/land_check.log`).

## The changes
Every new spelling is in Ego_r + FableWin (the build notes each set in the row's `Name fix (PLAN3 S2_SIG1)` comment), except the two marked
stand-in bindings. Bytes and relocations are unchanged (objeq_rename, or LEAFEQ where only an address-less inline helper's name moves).

| kind of change | rows |
|---|---|
| pointer -> reference / const pointer parameters | 0x009A77D0 ReadQuotedString (also private), 0x00A14EE0 IsNavigationMapLoadedWithSectionName (also const), 0x00977290 JackFloatUp ctor (also `float` member), binders 0x00A89380 (CalculateTextureChangeFlags(const C3DMesh2&)), 0x00AA0DC0 (CalcLocalBoneTransformation(C3DKeyframe&)), 0x00BB8090 (ApplyPixelShader(const CPixelShader&)) |
| access letters (private / protected) | 0x009D2160 / 0x009D21D0 CSmallVector<CCharString,8>::Allocate / Copy, 0x00AA8360 CChunkedFileSuperChunk ctor, 0x00B2A010 CEngine::AddEngineComponent<CEnginePrimitiveRenderer>, 0x00BE3660 (with the LANDSCAPE_EDGE_STRIP_SIDE forward enum) |
| `long` / `int` -> `bool` returns, written so VC7.1 keeps the full-register exits | 0x009E9AD0 CDateAndTime::operator==, 0x00A763F0 CANavQuadTreeNode::operator== (int-typed `&&`), 0x00A57BD0 C2DLineF::IntersectsWith(const C2DBoxF&) const (`||`), 0x00D90670 CCounter::operator> (the float compare returned directly) |
| const / unsigned letters | 0x00A67EA0 CVolumeTexture::GetVolumeLevel(long) const, 0x00BEBBB0 IsSimulationRunning(unsigned long) const |
| MS forward enums for `long` slots | 0x00B98BC0 / 0x00B9CB10 / 0x00BCE740 sub-primitive ctors (typed pointers + ERenderMode; the inline base ctor's address-less copy takes the new types, map only), 0x00950A30 ChooseIntoGroundState (nested `CAIStateGroup_JackDragon::EDragonState`, private) |
| function-pointer / callback types | 0x009B0470 CDefinitionManager ctor (`void (__fastcall*)(const CCharString&)`) |
| `bool` / `__int64` parameters with their callees | 0x00A15470 SetSwitchableNodesAsBlocked(long, unsigned __int64, bool): the callee 0x00A79240 binds its self `?SetSwitchableNodesAsBlocked@CNavQuadTree@@QAEX_K_N@Z` (was `?BlockRange@CNavQuadTree@@QAEXJJJ@Z`); 0x00A23B00 ProcessLoadingQueue(bool, double): the callee 0x009FC410 keeps its stand-in class (`?Process@CLoadingQueue_00a23b00@@QAEX_NN@Z`, letters only; its self is `?ProcessLoadingQueue@CResourceBank@@QAEX_NN@Z`, T3 nf303 / engine/CResourceBank.h) |
| binder class token | 0x0091C640 calls `?IsTargetInLineOfSight@CAIStateGroup_NymphAttack@@AAE_NPAVCThingCreatureBase@@@Z` (private); the CThing pointer read from the intelligent pointer is passed through a reinterpret_cast (CThingCreatureBase is only declared; same pointer) |
| const member | 0x009C8340 NGameText::CDataBankTextEntry::BeginLoading(unsigned long, CDataBank&) const (private; PGroup `mutable`) |
| quest-script ctor | 0x00E54310 (0x00E62830, the same edit, proved in the build and is held out: FINDINGS S2_SIG1-1): (CScriptDataBase*, CGameScriptInterfaceBase&); the row-local intermediate base's inline ctor takes the same types (address-less, map only) |

## Copies
- No row gains a COMDAT with a home. Six address-less inline helpers that HEAD already emitted under stand-in spellings are emitted under
  the new parameter types (NOHOME_gained.txt: CANavQuadTreeNode(float, float, uchar, uchar), three CEngineSubPrimitiveBase ctors, one
  CQuestScriptObject ctor), all unreached.
- No GetDef / GetSubDef copy changes.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 28 staged sources, 0 gained warnings; 1 note (a declaration added to the existing local model of CAIStateGroup_JackDragon) |
| tables | 7 deletes + 3 adds, misses 0; multi-target symbols 44 -> 44 |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1027, kit 1027 |
| 3d (orphan census) | 29 symbols lose their last address; 29,140 candidate objects; 0 define or reference any of them |
| 3b (residual binders) | 0 |
| regrade | 29 / 29 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | EQ 21, NOADDR 134, 0 NEQ gained (NEQ_AMBIG included); debt copies changed 0 |
| no-home copies | 0 stopping, 5 listed (unreached), 0 booked |
| vtgate2 | 9 objects with a vftable, 9 OK (verdicts unchanged) |
| 6b | 28 row objects, 0 clashes, 2 HEAD debt (unchanged: 0x00A67EA0's CVolume ctor copy, 0x00B2A010's DisplayProgress stand-in body); new-self check: 24 new selves, 750 objects read, 2 identical pick-any copies (0x009CFBC0's CSmallVector Allocate / Copy, comdat_cmp IDENTICAL) |
| rename equality | OBJEQ_RENAME PASS 27 rows; LEAFEQ PASS 0x00977290 (92 B) |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 29 moves = EXPECTED_MOVES (all split_fixable -> agree_pdb); 0 addresses gain a spelling outside it |
| 8b | 10 T3 lines added |

**Tracker moves (29):** 0x0091C220, 0x00950A30, 0x00977290, 0x00988140, 0x009A77D0, 0x009B0470, 0x009C8340, 0x009D2160, 0x009D21D0, 0x009E9AD0,
0x00A14EE0, 0x00A15470, 0x00A23B00, 0x00A4D330, 0x00A57BD0, 0x00A67EA0, 0x00A763F0, 0x00A768C0, 0x00A79240, 0x00A8E5C0, 0x00AA8360, 0x00B2A010,
0x00B98BC0, 0x00B9CB10, 0x00BCE740, 0x00BE3660, 0x00BEBBB0, 0x00D90670, 0x00E54310 split_fixable -> agree_pdb.

**Per kind (signature, 93 lines):** passed 28, failed 10, held 1 (0x00E62830, proven; gate defect, now fixed at c85d4c8b64), unopened 54.
- Failed (one build round each, reverted, T3_ADD):
  - 0x009BADD0: the inlined Init helper would take the strong home 0x009BA9D0's name. pk_all finds the copy EQ, but the home is NODUPLICATES.
  - 0x00A37360: the protected dtor renames the TU's `??_G` copy onto the 0x00A38080 home, and that copy is NEQ (80 v 78 B).
  - 0x00A5C300: the asm macro operand does not compile with a reference parameter.
  - 0x00D68F00 / 0x00D80C30: the OnPersist rows 0x00D69450 / 0x00D80E10 define the same ctors under the old spelling.
  - 0x009BAA10: proves, but 0x009BAE10 defines the same Init under the old spelling (gate 3d, first run).
  - 0x00A02C00 (GrowFreeArea with the nested CHeader and its four callees), 0x00AFE220, 0x00AFE2A0, 0x00B50C80: they prove, but gate 6b (S2_CST-2)
    finds the new self already strongly defined by another landed row (0x00A02DF0, 0x00AFCC30 / 0x00B03CA0, 0x00AFCC30, 0x00BB6B50; second run).
- Unopened 54 (LEFT.tsv, each with its reason):
  - 4 do-not-reopen.
  - 4 CThingCreatureBase& ctor selves (S2_08-3 shape; header round).
  - 1 N1 lib_data_stream row.
  - 5 STLport parameters.
  - 2 header-class renames read (CAInputProcess, CAFile).
  - Prior-T3 lines.
  - 0x009D6100's BeginReadDataAutoAlloc line (CCountedPointer port).
  - The rest, not opened this round: type renames onto header classes, CArray / CIntelligentPointer parameters.

Multi-target before/after: each respelt self 2 -> 1; 0x0091C220, 0x00988140, 0x009D2160, 0x00A4D330, 0x00A79240, 0x00A8E5C0 2 -> 1
spelling. LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 lines
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 5 listed (above, unreached), 0 booked.
- Orphan census: 29 symbols, 29,140 candidate objects, 0 definers or referrers. Every old self is in the census. (Gate run 1 found 0x009BAE10
  defining the old Init, so 0x009BAA10 left the kit; run 2 stopped at 6b on four rows, which left; run 3 stopped at 7c on the address-compare defect.)

## T3
- Fixes no T3 line outright. nf303 narrows (0x00A79240 is now bound by its PDB self; 0x009FC410's binder 0x00A23B00 keeps a stand-in class).
- Adds 10 (T3_ADD.tsv): 0x009BADD0, 0x00A37360, 0x00A5C300, 0x00D68F00, 0x00D80C30, 0x009BAA10, 0x00A02C00, 0x00AFE220, 0x00AFE2A0, 0x00B50C80.

No S kit follows: no COMDAT selection changes and no GetDef / GetSubDef copy changes.

## Landing
Independent of the other pending kits (S2_LV1 touches different rows).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SIG1 \
      "land: twenty-eight signature lines take their PDB spellings on the models the rows already carry (PLAN3 kit S2_SIG1)" \
      "PLAN3 N2 S2_SIG1: objeq_rename 27 + LEAFEQ 1, 0 LNK2005, 29 tracker moves, 7 table deletes + 3 adds; no header; 10 T3 adds."
