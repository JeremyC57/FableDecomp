# NF542 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF542. Lock owner NF542.
Tools: NF539's tools/, hptools/, hp18tools/, tracker/ copied (agentNF539 -> agentNF542, W501_OWNER NF542). New: tools/screen542.py (item 4
pool + exclusions), tools/hdrtest542.py (NF533-1 header test by text, class-scoped, full signature; `--swap` planted control),
tools/textcen542.py (text census: other sources defining the new self), tools/chainA..E.sh, tools/job_link542.sh, tools/job_linkI1.sh.

## HEAD
- Screen and reading before the message (no base, orig/ or lock). "HEAD moved" (d0215db16f, NF540 + NF539 landed, agree_pdb 32,292).
  Marker checked absent before the base and before each lock round. base1 (work/trk/base1): REPO_STABLE, agree_pdb 32,292 = the
  coordinator's figure. Every orig/ copy, lock, gate, census, link and tracker run is on that base; at hand-back every orig/ file (and the
  0x0066FF20 test) is cmp-equal to the tree and no rebuild/include or rebuild/oracles file is newer than base1.

## Run dirs (20 rows, all full gates)
| run | item | rows | units |
|---|---|---|---|
| I3 | 3 (NF539-1 pulled units) | 0x009C5110 + 0x009C5310; 0x00449CB0 + 0x0066FF20; 0x006C59A0 + 0x00684050 | 009c5110 / 00449cb0 / 006c59a0 |
| I2 | 2 (F539-4) | 0x007BBA50 | own |
| I1 | 1 (F539-7) | 0x007412B0 + 0x00741390; 0x00873A10 + 0x00873930; 0x008D8120 + 0x008E3A20 | 007412b0 / 00873a10 / 008d8120 |
| S4 | 4 (screen) | 0x008E5750 0x008802B0 0x0083BD80 0x008006D0 0x00723AC0 0x004C0000 0x0048F1F4 | own |

## Item 3 -> I3: the NF539-1 tie broken by the call target (RULINGS_NEEDED NF542-2)
- Ego_r.exe and FableWin.exe (both PDB-named, scratchpad/pdb/debug tlc) disassembled at the twins of the agree_pdb callers; every call
  resolved against ghidra_out/naming_stragglers/<exe>.signatures.tsv (batches/I3/evidence/call_targets.txt, names and addresses only).
  - 0x009C5110: retail InitBuffers 0x009C5310 calls it; FableWin InitBuffers calls ClearBuffers (Ego_r inlines it). Callee shape: Ego_r
    ClearBuffers = lock, DeallocateMemory, two GlobalFree, 85 B = retail 85 B; ResetTotalNumberOfBytesWritten is a 23-byte counter reset.
  - 0x00449CB0: **UpgradePlayerToMainPlayer, not NF539's SwapInPlayerToMainPlayer.** Retail 0x0066FF20 calls 0x00449CB0 between GetPos
    and GetSpiritDefName; Ego_r SwapToHero (0x00677640) and FableWin SwapToHero (0x020D73C0) call UpgradePlayerToMainPlayer there, same
    callee sequence. Callee shape: 0x00449CB0 calls SwitchPlayerCharactersWith, GetPControlledCreature twice and CThing::Kill, as Ego_r's
    Upgrade (0x004455D0); Ego_r's Swap (0x00445560) calls only GetPlayer / GetMainPlayer / SwitchPlayerCharactersWith. (Size alone, 99 v 97 /
    124, pointed the other way.) NF539's pending hand-back still carries the wrong spelling (F542-4); no landed file does.
  - 0x006C59A0: retail DecriminaliseAllKnownCrimes 0x00684050 calls GetDeedFromHandle 0x006C58F0 and 0x006C59A0, no other class member;
    its Ego_r (0x00591D30) and FableWin (0x01F48B90) twins call only GetDeedFromHandle and Decriminalise. The other four QAEXJ addresses
    are not called there.
- Rows: NF539's D1 / D2 edits for 0x009C5110 / 0x009C5310 / 0x006C59A0 / 0x00684050 (+ an NF542 evidence comment); 0x00449CB0 and
  0x0066FF20 rewritten to UpgradePlayerToMainPlayer (0x0066FF20 keeps NF539's GetSpiritDefName `const`; its test respelled:
  batches/I3/tests/0066ff20_test.cpp). Objects rename-only (rename_proof: code + relocation blocks SAME, llvm-nm equal under the rename,
  non-text sections equal). 0x006C59A0's leaf-referenced NEQ ?find@CDeedMap strong copy is HEAD's, identical: HP31-1 (DEBT.tsv; land_check's
  pk stage stops on it by design, as NF539 D1).
- TABLE_CHANGES: 2 replace, 3 add (UpgradePlayerToMainPlayer, GetSpiritDefName QBE, InitialisePlayerCharacterAs: R495-2), 1 delete (the stale
  PAU GetPlayer line, NF539-4 (a): the coordinator's token census decides). apply_table --dry: misses 0, multi-target 21 = 21.
- DESCRIPTIVE.tsv: 3 REMOVE lines; CATALOG.tsv / relabel.tsv: 3 relabels. T3 482 / 1028 pull and restore (1028 closable under NF539-4 b).

## Item 2
- F539-4 -> I2 0x007BBA50: `bool IsAngry() const { return DistPushed > g_angryPushDistance; }` compiles to retail's `mov eax,1` / `xor
  eax,eax` bytes (the if / return-true form gives `mov al,1`, 22 B). Object rename-only. The table already binds the PDB spelling here.
- F539-8 (0x007E50C0 / 0x007E5680): the PDB spelling of 0x013BAE1D is ?BettingActive@CTCAIScratchpad@@2_NA (three PDB sets; tabled by the
  landed 0x007E5570, pinned by agree_pdb Set/GetBettingActive). It can only be reached through engine/CTCAIScratchpad.h, which these
  row-local rows cannot include: a port (F542-2, with T3 1077 / 1187). Not probed.
- F539-5: unchanged; written up (F542-3).

## Item 1 -> I1 (RULINGS_NEEDED NF542-3)
- Demote (NF538-1) probed for all owners: it drops ??_7 / ??_G / ??_E (0x00873930) or every symbol (0x008E3A20), so it changes more than
  the one symbol. Pick-any form: owner ctor `__declspec(noinline) inline`; 0x00873930 changes only that symbol strong -> pick-any (NF540-3).
  The two implicit-destructor owners (0x00741390, 0x008E3A20) need the ctor emitted for their vtable and leaf, so they also take the
  anonymous-namespace placement-new helper (the landed 0x00550A70 form, <new>). 0x00741390's ctor was an 86-byte stand-in (NEQ): it takes
  retail's body (`CModeStandBase(thing), Filter("SCREAMER_AGGRESSIVE")`, R491-6) and its copy now reads EQ at 0x007412B0 (146 B).
- Self rows: NF539's respell + row-carried `inline` + the same helper. Every ctor copy reads EQ at its address in pk --addrs (0x007412B0,
  0x00873A10, 0x008D8120); gained ??2@YAPAXIPAX@Z EQ at 0x00405C10 (leaf n, reach n) and the ?A0x helpers (NOADDR). Leaves raw-equal all six.
- Compiled census (36 HEAD sources naming the classes or including their headers): no other definer of the old or new ctor spellings;
  0x0096DBC0 / 0x008C4990 only reference the new ones.
- Link (EXPECT first): unit +0; control 1 (plant of new 0x007412B0) +1 = the helper; control 2 (HEAD's strong 0x00873930 in the new set)
  +2 = the ctor (strong v pick-any) and Alloc, as stated.
- 0x00A76580 + 0x00A7D900 not ported (F542-1).

## Item 4 -> screen + S4 (RULINGS_NEEDED NF542-1)
- Pool: NF540's INVENTORY (NF539 has none): P4 / P6, klass >= CF: 585; t3 empty 452; hold empty 445; in_flight empty 444; still in the
  committed status/OPEN.tsv 352 (re-run after "HEAD moved"); minus HOLDS / HEADER_QUEUE / T3 cols 2-3 / live locks / NF539-NF540 hand-backs
  / NF541 locks: 339; minus rows NF533 / 535 / 537 / 539 probed, held or wrote a verdict on: **275**. Literal reading (every address in
  their screen listings, which include NF533's whole screen533.tsv): **0**.
- NF533-1 header test by text (screen/hdrtest.tsv): pass 233 (header declares the PDB form 176, no declaration 52, no header 5), manual 41
  (textblind 10, other declarations 29, undemangled 2), hold 1. Swap control (screen/hdrtest_swap.tsv): 174 of 176 flip to hold, 2 to manual.
- Ranked (screen/SCREEN_RANKED.tsv): text census of other definers (61 rows, the F539-7 trap), header inline bodies, enums without an
  engine header, class moves, stand-in -> real types. 7 probed best first (self-only old spelling, access / const / pointer -> reference).
- S4: 7 rows on their row-local models, every object rename-only (rename_proof). 0x0083BD80's first tracker run split the agree_pdb
  0x008388D0 (its untabled pointer-form base call); its row-local base declaration takes the PDB spelling (protected, const C3DVector&),
  re-gated (sub-batch S4b, merged; evidence/name_gate 5 -> 3) and the rerun reads 0 new splits.

## Gates (all four run dirs)
- vland strict HEAD = new: identical WARN sets 20/20. STRICT=0: RELOCATION_MATCH / MATCH, behaviour PASS 20/20, HEAD = new.
- Leaf raw-equal 20/20 (objcmp). .drectve equal 20/20. pk_all --leaf --addrs: `# leaf` names the self; NEQ only HEAD's own (0x006C59A0's
  ?find, 0x008E3A20's ??_G CIntelligentPointer<CThingCreatureBase>, leaf n reach n, both in HEAD); 0x00741390's HEAD NEQ ctor now EQ.
- name_gate: one fewer on every respelled self; binders 0x009C5310 / 0x0066FF20 / 0x00684050 gain the RELOC_NAME line against the HEAD
  catalog label that I3's catalog relabel removes (as NF539).
- Layout (layout523, clang): SAME 20/20, sizeof equal.
- Emitted vftables (grade JSON `vftables`) equal HEAD v new 20/20. Slots against retail's vftables (witness501s slots_obj + derive): I3 / I2 /
  S4 emit none; I1's six objects read 65 exact / 26 other-witness / 29 missing slot pairs, and the derive output (PAIRS.tsv,
  SLOT_TABLE_CHANGES_1.tsv: 24 slot add lines) is byte-identical on HEAD's objects (batches/I1/evidence/slots): HEAD debt (DEBT.tsv), no
  slot read changes, nothing added here.
- Callee / definer gate (calleegate502 v u_ALL's rec): callee PASS, definers PASS, planted control FLAGS for 20 / 20.
- Definer link per run dir (EXPECT first): unit +0 in all four; controls exactly as stated. S4's link and layout were rerun on the re-gated
  0x0083BD80 object (unit +0, control +1; layout SAME).
- NF535-1 includer check: no file in rebuild/src or rebuild/tests includes any I1 source.
- HOLDS.tsv lines that close: 161 / 162 / 163 with I3; 156's 0x007BBA50 half with I2 (its 0x00798DD0 half stays: F539-3).
- Table: re-derived per run (evidence/table_rederive.txt). I1's GONE lines for 0x00873930 are slot-witnessed lines (the grade JSON's
  `vftables`, equal HEAD v new), not leaf pairs: no change. All four together: apply_table --dry misses 0, 21 = 21 (evidence/apply_table_dry_ALL.txt).

## Tracker (EXPECT first: tracker/EXPECT_NF542_A.txt; REPO_STABLE 7087f68f...)
- u_ALL: agree_pdb 32,292 -> 32,306 (+14), agree_descriptive 2,087 -> 2,084, split_fixable 3,985 -> 3,974; 0x004498C0 narrows 4 -> 3;
  0 NEW_SPLIT (tracker/trkdiff_ALL.txt, trkdiff_ALL_spellings.txt). Per run: I3 +3, I2 +1, I1 +3, S4 +7. Every row expected to close does.
  The sandbox drops 0x00873930's slot-witness lines (relpairs carry leaf pairs only): 20 agree_pdb slot targets read CHANGED with the same
  single spelling; the landing touches none of those lines.
- Contingent: I3 (+3) on NF542-2; I1's units 007412b0 / 008d8120 (+2) on NF542-3; S4 (+7) on NF542-1. Firm: I2 (+1), I1 unit 00873a10 (+1).

## Process notes / departures
- One cleanup command was refused because it chained an `rm -f /dev/null` I should not have written (against the brief); not repeated.
  Stale I1 outputs were moved aside to work/old1 instead; finished tracker sandboxes cleared with clean.py.
- A FOLLOWUPS heredoc ran backticks as commands (harmless: `class`, `_Methods` not found); the file was rewritten from a quoted source.
- job_link542.sh recompiled the S4 census into work/cen_S4 before failing on a missing lk dir; the S4 link was rerun by hand on work/cenS4.
- One `cp <obj> /dev/null` slipped into a command (a no-op read; the brief forbids /dev/null as a cp argument); not repeated.
- After the gates, 0x00741390's header comment (lines 19-20, "body not reconstructed here ... no emission helper") was corrected, same line
  count; the object compiled from the same path before and after differs in one .debug$S byte only (llvm-nm, code + relocations and every
  non-debug section equal: work/cc).
- screen/SCREEN_RANKED.tsv regenerated from the post-"HEAD moved" screen files: identical address set and verdicts to the first pass.
