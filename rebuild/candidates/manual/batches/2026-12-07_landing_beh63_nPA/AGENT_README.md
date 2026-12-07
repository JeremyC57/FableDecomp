# BEH63 run nPA (batch form, R56-2): new tier-1 0x00902021 ?Alloc@CAIStateGroup_PerformAction@@SIPAVCAIStateGroupBase@@XZ (lands AFTER uPA)
- /Os, 36 bytes: operator new(0x18), null test, the implicit PerformAction ctor inlined (call 0x008FE95B = the template's protected ctor
  ??0?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE@XZ, then the vftable 0x0128B398 store). The sibling 0x008FEF4B form.
- R1: Ego_r + FableWin mark the PerformAction default ctor public compiler-generated, so the row defines the header's
  FABLE_RETAIL_CAISTATEGROUP_PERFORMACTION_R1_IMPLICIT_CTOR (no declaration) and the implicit ctor inlines. Option S: 0x008FEF8B is the same implicit
  ctor's out-of-line COMDAT (LNK2005 on a whole link, as HEAD's sibling pairs).
- Headers: uPA's two overlay headers (HEADERS/, identical to uPA's); no further change.
- Binding: the base ctor spelling comes with uPA's TABLE_CHANGES (replace, witness 008fef8b); ??_7CAIStateGroup_PerformAction@@6B@ is an existing line.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + test PASS (vland.log). relocsym2 OK: operator new, the template ctor, the vftable
  (logs/relocs.txt; 5 unreferenced COMDAT copies: the vftable's ??_E / slot copies). objcheck9: bad 0 of 1 (with uPA's SELF_SYMBOLS).
- vtgate2 with uPA applied (logs/vtgate2.txt): 0x0128B398 14 / 14 OK, GATE2 OK (at HEAD, before uPA, slot 11 is the old stand-in: 2 BAD lines).
- pk_all (worktree, PK_post.tsv; main-repo HEAD bindings, logs/pk_main.txt): EQ 2 / NEQ 0 / NOADDR 2.
- DERIVED_TABLE_CHANGES_proposed.tsv: 2 slot lines (IsRunnable -> 009352b0, Update -> 009352c0), PDB spellings, slotscreen ok 2 / 2, bound nowhere
  else; the sim's other derived lines are ??_E / ?v00@ (not landed).
- Combined sim uPA + nPA (logs/sim_PA, CATADD = the oracle line of $S/batch/BEH63_bPA_oracle.tsv): tracker moves = uPA's 8 (nPA adds none:
  0x00902021 is already agree_pdb by its binding); witness pre PASS 8, derive 8 / 8 RELOCATION_MATCH, 0 rows miss a pair, control 9 / 9 reproduced.
- Option S (R52-1 / R58-1): evidence/LINK_R52.txt, link.exe with uPA's objects: the one LNK2005 ??0CAIStateGroup_PerformAction@@QAE@XZ (implicit
  ctor COMDAT v 0x008FEF8B), as the R58-1 CAIStateGroup Alloc / ctor pairs.
- The DERIVED lines repeat uPA's (witness 008fef8b) with this row as a second witness.
