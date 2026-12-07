# runs/nfb (DEF50): 0x00578A8D is CCountedPointer<CComponentContainer>::ReleaseData (F49-3), and 0x00570332 joins batch A

| row | was | now |
|---|---|---|
| 0x00578A8D | `??1?$CCountedPointer@VCComponentContainer@NUISystem@@@@QAE@XZ` (descriptive_names: one-source caller binding) | `?ReleaseData@?$CCountedPointer@VCComponentContainer@NUISystem@@@@QAEXXZ` (FableWin.pdb, one PDB), the 0x00429160 form |
| 0x00570332 | unchanged self | the DEF49 batch-A recipe (`FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27`), held there only for F49-3 |

## Why ReleaseData (both spellings are FableWin.pdb names, so structure decides)
- Retail 0x00578E4A is a 5-byte `jmp 0x00578A8D`: the NUISystem-TU ~CCountedPointer<CComponentContainer> stub, exactly the landed CAction
  pair (ReleaseData 0x00429160, dtor 0x00429B72 `jmp 0x00429160`) and CComponent pair (0x004291DE / 0x00429C72).
- The direct calls at 0x00571249 (inside 0x00570332), 0x005721C3 (inside 0x00571280) and 0x00578C37 (inside ShareData 0x00578C2A) reach 0x00578A8D;
  the landed 0x00570332 / 0x00571280 leaves relocate to it as ReleaseData (FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA).
- The table line `??1..CComponentContainer..@@QAE@XZ 00578a8d 00570332` was NOT_REPRODUCED at HEAD (F49-3).

## Tables (TABLE_CHANGES.tsv), descriptive names, relabel
- delete `??1?$CCountedPointer@VCComponentContainer@NUISystem@@@@QAE@XZ 00578a8d 00570332`; add `?ReleaseData@..@QAEXXZ 00578a8d 00570332`.
- descriptive_names.tsv: remove the 0x00578A8D line (DESCRIPTIVE_REMOVE.tsv, the exact line); the new self is a PDB name. (The tracker simulation used the worktree file minus that line.)
- relabel: 0x00578A8D -> CCountedPointer<NUISystem::CComponentContainer>::ReleaseData.
- Test: links the row's ReleaseData (FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY), was the dtor.

## Gates
- Grades: both RELOCATION_MATCH PASS non-strict and strict, HEAD and new. relsym 0; ppcheck same; vtgate2 new OK.
- pk_all: 0 new NEQ. 0x00570332's ??_GCActionParamSLONG copy NEQ -> EQ under the simulated binding (x/b/probe7.txt).
- R41-1 census (evidence/R41_CENSUS_CCOMPONENTCONTAINER*.txt): the 30 landed sources naming CComponentContainer plus the 2,228 that include
  its header chain without naming it, compiled; none of the 2,228 defines either symbol; three objects
  define the copies (0x00570332, 0x00571280, the row). Their ReleaseData copies are already EQ at 0x00578A8D (leaf relocations); their ??1
  copies are NEQ at 0x00578A8D at HEAD (the full body vs the dtor COMDAT) and leave the comparison with the deleted line. Nothing newly NEQ.
- Link: 0 LNK2005 both orders. Tracker 1 move (0x00578A8D agree_descriptive -> agree_pdb). Witness: both table lines reproduced.
