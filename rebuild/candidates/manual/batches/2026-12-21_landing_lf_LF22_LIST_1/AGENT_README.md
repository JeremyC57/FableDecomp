# LF22_LIST_1: Seven STLport list members leave their stand-in spellings for the instances their callers bind

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF22_LIST_1.tsv`, `logs/edits.patch`). Built at df5278d3c1. Gated at df5278d3c1: `KIT_LF22_LIST_1_GATES_PASS` (`logs/land_check.log`).

**Rows (7).** 0x0057929A `?insert@?$list@VCSliderAnimator@@V?$allocator@VCSliderAnimator@@@std@@@std@@QAE?AU?$_List_iterator@VCSliderAnimator@@U?$_Nonconst_traits@VCSliderAnimator@@@std@@@2@U32@ABVCSliderAnimator@@@Z` (was `?ListNode_InsertBefore_0057929a@@YGPAPAUInsertNode_0057929a@@PAPAU1@PAU1@K@Z`), 0x0065FDCD `?insert@?$list@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@2@U32@ABV?$CCountedPointer@VCVillageTaskCarryCrate@@@@@Z` (was `?ListNode_InsertBefore_0065fdcd@@YGPAPAUInsertNode_0065fdcd@@PAPAU1@PAU1@K@Z`), 0x00660539 `?push_back@?$list@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCVillageTaskHorn@@@@@Z` (was `?ListPushFrontWrapper_00660539@ListWrapper_00660539@@QAEXK@Z`), 0x00660587 `?push_back@?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@Z` (was `?ListPushFrontWrapper_00660587@ListWrapper_00660587@@QAEXK@Z`), 0x005932A3 `??1?$_List_base@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAE@XZ` (was `??1list_T_005932a3@std@@QAE@XZ`), 0x00593B03 `??1?$_List_base@U?$pair@VCCharString@@V1@@std@@V?$allocator@U?$pair@VCCharString@@V1@@std@@@2@@std@@QAE@XZ` (was `??1list_T_00593b03@std@@QAE@XZ`), 0x005D864B `??1?$_List_base@U?$pair@VCWideString@@J@std@@V?$allocator@U?$pair@VCWideString@@J@std@@@2@@std@@QAE@XZ` (was `??1list_T_005d864b@std@@QAE@XZ`).

**Headers.** none. Explicit instantiations of stlport/fable_containers.h list / _List_base members (the landed 0x00440E40 form).

**Source.** main 2026-12-21 scope: STLport helper ports by container family, group-2 split_unknown rows with one clean STLport spelling (FEASIBILITY R8a); list family.
**Binders.** Every binder already spells the target std instance; no binder edit. 0x0057953E (list<CSliderAnimator>::push_front) is a row-local STLport model; the others compile from shared headers.
**Rows.** Size TUs: two list::insert, two list::push_back, three ~_List_base.
**Home changes:** none. **Header changes:** none.

**Link items cleared (7).** group 2 split_unknown: each row's self spelling becomes the spelling its callers already use.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (7).** 0057929a split_unknown -> agree_descriptive; 005932a3 split_unknown -> agree_descriptive; 00593b03 split_unknown -> agree_descriptive; 005d864b split_unknown -> agree_descriptive; 0065fdcd split_unknown -> agree_descriptive; 00660539 split_unknown -> agree_descriptive; 00660587 split_unknown -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Seven STLport list members leave their stand-in spellings for the instances their callers bind, 7 rows, 7 tracker moves (LF3 kit LF22_LIST_1)`
- Body: `Seven list helpers take the STLport names their callers already use instead of stand-in names. Built at df5278d3c1: 7 tracker moves expected (EXPECTED_MOVES.tsv).`
