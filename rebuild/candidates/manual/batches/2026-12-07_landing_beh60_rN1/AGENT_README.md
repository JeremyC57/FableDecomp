# BEH60 run rN1 (land_scripted): CAIStateGroup_MinionReactToNoise slots 1 and 11 onto the header's VIRTUAL_MODEL (unblocks nN1 0x00900B01)
| address | old self (made-up) | new self (Ego_r + FableWin) | retail references |
|---|---|---|---|
| 0x0091CC90 | ?Initialise@CAIStateGroup_MinionReactToNoise_Methods@@QAEXXZ | ?Initialise@CAIStateGroup_MinionReactToNoise@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z | 1 vftable dword (0x0128A104 slot 1) |
| 0x0091CDC0 | ?IsRunnable@CAIStateGroupMinionReactToNoiseMethods@@QAE_NXZ | ?IsRunnable@CAIStateGroup_MinionReactToNoise@@UAE_NXZ | 1 vftable dword (slot 11) |
- Both rows define the PDB member on the header's existing FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTONOISE_VIRTUAL_MODEL over the polymorphic CAIStateGroupBase (_MEMBERS;
  IsRunnable's GetWorld from _GOTOBED_WORLD). No header edit.
- 0x0091CC90: the PDB five-parameter Initialise; the tail call to the base CAIStateGroupBase::Initialise 0x008FCEC0 (`jmp`) is now the landed self
  ?Initialise@CAIStateGroupBase@@UAEXAAVCAIBrain@@...@Z instead of the made-up @FableReactBaseInit_91cc90@4 (TABLE_CHANGES: delete that line, its only witness).
  Text identical to HEAD but that relocation. The test is rewritten for the five-parameter form (same pass pattern REACTINIT_OK).
- 0x0091CDC0: the row-local empty CAIStateGroupBase and the multiple-inheritance stand-in go; the stand-in getters stay as a row-local view (BEH59 rS2 recipe).
  Function instruction- and relocation-identical to HEAD (fdiff 0); the view's unreferenced inline COMDATs are pick-any (pk NOADDR), as HEAD's.
- Census: old selves only in self_symbols.tsv (and auto-re-candidates.tsv's module label for 0x0091CDC0, a catalog label); @FableReactBaseInit_91cc90@4 only in
  reloc_bindings.tsv and the two HEAD files this run replaces. Retail callers: none (the two vftable dwords).
- T3: nf320 / nf322 / nF325 (all 0x0091CC90: "skipped-port ... callee port: HEAD Initialise() takes no parameters and calls a made-up FableReactBaseInit") ask for
  exactly this port: retire them by exact content (T3_PULL.tsv).
## Gates
- Link test for the stand-ins kept (logs/LINK_R52.txt): the respelt 0x0091CC90 / 0x0091CDC0 objects with nN1's 0x00900B01, VC7.1 link.exe: 0 LNK2005.
- vland --recheck-landed strict leaf: RELOCATION_MATCH + PASS 2 / 2. Strict headers: 0x0091CC90 RELOCATION_MATCH (strict-clean; HEAD was not);
  0x0091CDC0 HEADER_POLICY as HEAD (its row-local CThing / CWorld / ... models, unchanged; one warning fewer: CAIStateGroupBase).
- pk_all: 0x0091CDC0 NEQ 2 (stand-ins 0x0040F020, 0x008D46D0), the same 2 at HEAD. vtgate2: GATE2 OK.
- Tracker: 2 moves rtti_identified -> agree_pdb. Witness with nN1 (logs/sim_N1): 3 / 3 RELOCATION_MATCH, 0 missing pairs, control 2 / 2 reproduced.
- land_check pre: no-claim copy with T3PORT="0091cc90:nf320 0091cc90:nf322 0091cc90:nF325" PASSES; the stock one stops at the claim line.
