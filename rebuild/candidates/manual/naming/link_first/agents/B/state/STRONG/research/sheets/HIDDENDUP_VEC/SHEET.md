# HIDDENDUP_VEC: strong copies of vector growth and copy helpers in caller objects
(SR17, reading only: nothing compiled. Drafts are NOT compiled.)

## Names: no home changes. The strong copies leave four caller rows.

## Rows to edit (4)
- 0091c9c0 (draft): defines vector<const CThing*>::_M_insert_overflow strong; home 0049c370. Port from the local model to engine/CThingSearchTools.h, on the define set of the landed twin 00905d10 (Bind3 there, Bind2 here). The copy is
  then the shared header's pick-any body, which was measured equal to the home (216 bytes) in other rows.
- 007c99f0 (drafts/007c99f0.edit.txt): defines vector<CDefIndex>::_M_insert_overflow strong; home 004e8c1a. Its own function never calls it: delete the body, leave a declaration. Second strong specialisation in the same file: the
  CDefPointer<const CCreatureGenerationFamilyDef> one, home 007ca250: `template<> inline`.
- 007b5530, 007b5560 (drafts): thin rows of 007b3760 (CTCGuard::OnSerialise), whose present object defines both pick-any under the full STLport names. 007b5560 then has no strong `__copy_aux` any more.

## Settled: do not decide again
- The homes 0049c370, 004e8c1a, 007ca250, 007b5400 are not edited here.
- The selves of 0091c9c0 and 007c99f0 stay; 0091c220 (binder of 0091c9c0) is unaffected.

## Other sheets
- BRIBE_COPY (kit B_SH_TROLL) has 007b5530 and 007b5560 as respellings "from the drafts in src/", but it has no src/ folder. The thin rows here give the same two selves. Its row 007b5400 stays with it; 007b5400 can be a thin row of
  007b3760 as well. Run these two rows in one kit only: either there or here.
- VECOVF_MEMBERS asks for the compare 007ca250 v 007c99f0; that is edit 2 of 007c99f0.
- `bribe` names 007b3760 without an edit.

## Follow-ups, not in this kit
- 00778b30 and 00877c40 bind 0049c370 under stand-in names. The Leaf lines of 0049c370 and 004e8c1a are cut short (SR17/SELFLINES).

## Read or inferred
- Read: sources, the twin, symbols of the objects of the present texts, retail calls. Inferred: that the twin's define set gives 602 bytes for Bind2, and that FrameUpdate of 007c99f0 keeps its call with an inline specialisation.
- If 0091c9c0 does not fit after the port: keep its local model and only write its specialisation `template<> inline` + noinline, then compare with 0049c370.

STATUS: READY TO TRY (0091c9c0 has the shape question; 007c99f0 and the two thin rows are independent of it)
