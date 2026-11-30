# NF522 notes (2026-11-30): T1 census finish, gated batch T1 (3 rows), item 3 read-only findings

Setup: NF521's tools/, tracker/ and hp18tools/ were copied, with agentNF521/agentNF520 -> agentNF522 and owner -> NF522. witness501s.py
was copied from r28/nf501 (not needed: no batch object emits a slot). New tools: full522 / cen522a / scr522 / sum522 / merge522
(census), chain522.sh (the chainG517 chain with no header overlay, since no header is edited), mapeq522.py (R521-1 symbol half), all
in tools/.
- Base tracker (base512.sh): agree_pdb 31,996.
- HEAD moves during the run: 9f6581729d (HP27), then 2d9a2b1dff (+1,842 slot lines in the table). The batch rows were copied after
  the first move. The table dry run and the tracker A/B were rerun after the second move.

## Item 1: census (CENSUS.md, T1_STATUS.tsv, evidence/)
- **Pool defect:** binder_spelling is cut at 160 characters (76 lines). Restored from reloc_bindings.tsv: 76 of 76, each unique.
  **42** of the restored spellings equal the target's PDB spelling, so those lines are artifacts of the cut (already_pdb).
- (a) The 918 untested lines:
  - already_pdb 42;
  - qualifier-only 1;
  - code-neutral types 80 (ptrref 51 / tagkw 53 / const 33 / enum 25 / long 23);
  - risky 17;
  - name-only 13 (all template <-> plain or `??_G`, so none is a rename);
  - type changes 241; scope changes 478; extern-C stand-ins 46.
- (b) standin_alias 284: 56 lines (42 binders) include the real header. In 0 of them does the header declare the member
  unconditionally; 37 declare it only under an opt-in the row does not define; in 19 the name was not found (a text match, so it can
  miss inherited or templated members).
- (c) needs_port: 955 lines / 361 headers before the hold screen. Top headers by binders: CCountedPointer 28, CThing 21,
  CMessageEventManager 19, CThingSearchTools 18, CPersistTraits 17.
- (d) T3 holds the binder on 440 lines (332 binders). Stale: 9 (control line 39 caught). NF523 hold: 1 (line 38, binder 0x00590D32,
  target 0x004433F0). HP27: 1.
- **Header resolution misses the shared non-engine headers.** CCharString / CWideString live in rebuild/include/fable_string.h, so
  765 / 1328 / 1866 are needs_port, not tryable. The census looks only at engine/<Class>.h, so other fable_*.h classes may be
  mis-screened the same way (FOLLOWUPS F522-3).

## Item 2: batch T1 = 3 rows, full gates, ready to land (agree_pdb +1)
DEBT.tsv has a line for each of the 3 rows. Rows and locks (NF522): 0x00646010 (pool line 3, R521-3), 0x00BDE860 (line 907), 0x008E6940 (line 1789). Each row is its own unit.
RENAME_MAP.tsv has 3 lines. The three new names are in Ego_r and FableWin; the three old ones are stand-in spellings.
- 0x00646010: the local free-function declaration `LongToWideString` -> `GFIntToWideString`, and its 3 calls. The Leaf line is now
  written out in full (it was `DrawStatBarOnLeft@CCrimeStatBar`).
- 0x00BDE860: in the local CTemporaryBuffer model, the dtor becomes `virtual ~CTemporaryBuffer();` and the `virtual void v00()`
  placeholder goes. The vfptr was already there, and retail's vftable 0x0129DFD8 has one slot. The object is on the stack, so the call
  stays direct, and no ??_7 / ??_G CTemporaryBuffer is emitted (llvm-nm, both sides).
- 0x008E6940: `protected:` around `virtual void FinishAction();` in the existing local CCombatActionBase model. The access change is
  UAE -> MAE; the brief's QAE -> UAE was a misreading. The qualified base call `CCombatActionBase::FinishAction()` stays direct. A
  `// Leaf:` line was added (the row had none).
- **Gates** (chain522, rerun after the Leaf edits; evidence in batches/T1/evidence):
  - vland HEAD = new RELOCATION_MATCH 3/3; strict-leaf PASS 3/3.
  - objgate ALL_EQ 3/3. MAPEQ: every map name is UNDEF on both sides, and nm is equal under the map.
  - strict r449d: HEADER_POLICY on all 3 rows, identical HEAD v new (debt, not worse).
  - leaf RAW_EQUAL 3/3. name_gate NO_WORSE 3/3 (15 -> 13, 1 -> 1, 28 -> 27). newname 0 conflicts. xrcheck 3/3 OK.
  - layout (lay515): CTemporaryBuffer 24 = 24 with a vfptr on both sides; CCombatActionBase 276 = 276; 0 fields moved.
  - pk --leaf on every new object: 0 leaf-referenced NEQ. 0x00BDE860 has 1 NEQ (??1CDataInputStream 0x00993B10, not
    leaf-referenced), which HEAD has too: debt (RHP25-2).
  - rgate507: callee differential + absolute PASS 3/3; definers PASS with the control flagging 3/3. No ??_7 / ??_G set changes
    (llvm-nm).
  - Definer link (stated first: deflink_expect_stated.txt), with the three target rows' fresh objects: 0 -> 0 duplicates. In HEAD the
    three old names are unresolved; in new all three new names resolve to the target rows. The plant added +1 as stated.
- **Table:** the re-derive finds 3 GONE lines. Each new pair is already recorded under the target row's own witness, so it is a
  duplicate, not an add (NF517).
  - The census of the old spellings' emitters (below) changes one of the three: TABLE_CHANGES = 2 deletes (?LongToWideString,
    ?FinishAction UAE) + 1 rewitness (??1CTemporaryBuffer QAE -> witness 0x00BE8920, R522-6).
  - apply_table --dry on the table after the 2d9a2b1dff move: delete 2, rewitness 1, misses 0, multi-target 21 = 21.
  - None of the 1,842 new slot lines names a batch witness (live table v rsroot copy: same 3 / 4 / 2 lines).
  - HAND_TABLE_CHANGES is header only.
- **Census of the old spellings' emitters** (the table keeps one witness per pair, so the tracker cannot show the others):
  - ?LongToWideString: the only call is in 0x00646010. 0x0042819A declares it but never calls it (F522-1).
  - ?FinishAction@CCombatActionBase@@UAEXXZ: of the 107 rows that call `CCombatActionBase::FinishAction(` (evidence/
    FINISHACTION_CALLER_ACCESS.tsv), 28 use the header (protected), 65 use protected local models, and 14 use public local models.
    Of the 14, only 0x008E6940 is virtual; the other 13 are non-virtual, so QAE. Text census, no objects.
  - ??1CTemporaryBuffer@@QAE@XZ: the fresh HEAD object of 0x00BE8920 (work/tc_be89; grade DIFFER) still emits it, so the line is
    rewitnessed, not deleted. 0x00A98910 stays split.
  - NF514 pk `--leaf` on 0x00BE8920's object: not run (it is not a stand-in table line removal; listed in FOLLOWUPS F522-7).
- **Tracker** (EXPECT_T1.txt first, revised before the second run; A = the tree at HEAD 8aef044e84, B = + overlay;
  evidence/trkcmp_T1b.txt): exactly as revised.
  - 0x00405F00 split_fixable -> agree_pdb.
  - 0x00A98910 stays split_fixable (QAE now witnessed by 0x00BE8920).
  - 0x00859A20 narrows from 7 spellings to 6 and stays split_fixable.
  - agree_pdb 31,996 -> 31,997; 0 new splits.
  - The first run, with 3 deletes, gave +2 (evidence/trkcmp_T1_superseded_delete3.txt).
- **T3** (T3_PULL.tsv): close 404 (answered); pull/restore 3241 with 0x00BE8920 left; restore 3100 unchanged (target match only).
- **Calibration** (CALIBRATION_PREDICT.txt was written before the gates; CALIBRATION.tsv): the reduced set would have reached the
  same verdict on 3/3 rows. 3 of the 10 calibration rows R521-2 needs.
- **Dropped or left out**, with reasons in T1_STATUS (status / batch NF522):
  - 517 and 313: the binder TU defines a stand-in body of the target, so a rename would hit a defined symbol.
  - 563: header lane (engine/CTCHaste.h line 74 is non-const).
  - 1642: adds a vfptr.
  - 27 / 28 / 29: R521-1 opt-in cases.
  - 765 / 1328 / 1866: not tried. They take the same local-model edit as 1789 (fable_string.h declares the PDB spellings); see R522-7.
  - 202 / 549: an enum is needed. 1826 / 1830: void* -> CBaseObject*.
  - The 11 template / ??_G lines.

## Item 3 (read only; no lock, no compile)
- **0x0043CB60:** the PDB self `??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z` is in Ego_r (one PDB, so it is used as
  proven). FableWin has the class's ??_E / ??1 / ??0. Retail vftable 0x01231720 has RTTI .?AV?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@.
  - The retail body only re-stores the vftable and deletes, with no call to ??1, so the dtor must be inline and empty.
  - engine/CTBaseSingletonNoDefaultAlloc.h line 7 declares `virtual ~CTBaseSingletonNoDefaultAlloc();` out of line. So this goes to
    the header lane (RULINGS_NEEDED R522-3). The table line `??_7CTBaseSingletonNoDefaultAlloc@@6B@ 01231720 0043cb60` would become
    `??_7?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@6B@`.
  - Before gating it, re-read 0x0043B570 and its slot pairs from HEAD 9f6581729d or later (coordinator).
- **0x00444F20 (inferred from the headers; no object read):** `??_GCPlayerGui@@UAEPAXI@Z` is in Ego_r and FableWin. The row is a made-up member `ScalarDeletingDestructor`
  calling `Dtor()`. A TU emits ??_GCPlayerGui only with CPlayerGui's vftable, that is, in the TU of its ctor (0x0043B570, HP27
  stay-off) or its dtor (0x0043A570), because engine/CPlayerGui.h declares both out of line. So the respell is an Option S thin row on
  one of those owners, or a header-lane form. Ruling R522-4.
- **CFadeInFadeOutBase ctor duplicate (HOLDS line 98; the inline claims are inferred from source and HP26's notes, no object read):** the two definers are 0x00436560 (retail's row; `// Leaf:
  ??0CFadeInFadeOutBase@@QAE@XZ`, strong definition) and 0x0082A460 (CMiniMapDisplay ctor). 0x0082A460 has a row-local
  `class CFadeInFadeOutBase` with an inline ctor (lines 53-70; HP26 link evidence). Retail 0x0082A460 inlines the ctor (its callee
  list has no 0x00436560), so porting it onto the declaration-only `_HP26_CTOR` would turn the inline code into a call. **Debt:** it
  needs an inline-ctor opt-in in engine/CFadeInFadeOutBase.h, so that 0x00436560 and 0x0082A460 both define the ctor as the same
  inline (pick-any) COMDAT, and 0x00436560 becomes its out-of-line copy. Header lane (R522-5). Not fixed here.
- **The 17 port_onto_header rows:** not started; out of context. They are still queued in the nf520 SLOT_QUEUE.

## Departures
- None of the hard rules was broken. A `git log` call was refused at setup; no git command ran.
- Locks taken: 0x00646010, 0x00BDE860, 0x008E6940, 0x007786F0. 0x007786F0 was released when it was dropped. The other three are
  released at hand-back.
