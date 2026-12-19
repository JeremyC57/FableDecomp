# MC2_SS_1: CV_SingingStonesScript::CSingingStone::Main 0x00ED3370

Gated KIT_MC2_SS_1_GATES_PASS on origin/FullDecomp 8f8f53931d (logs/land_check.log). Results:
- regrade 1/1;
- pk_all EQ 12, NEQ 0 (15 no-home copies listed, none stopping);
- 0 LNK2005;
- moves 1, expected 1 (00ed3370 - -> agree_pdb).

## The row
- 0x00ED3370 ?Main@CSingingStone@CV_SingingStonesScript@NScript@@EAEXXZ, 1584 B with its 4-entry switch table. RELOCATION_MATCH, test PASS.
- It is in the Ego_r.pdb name set, and sits at CSingingStone vtable 0x012F2C1C slot 1 (slot 0 is sdd 0x00ED2890, slot 2 is Init 0x00ED14E0).
- Body:
  - On a reload in the middle of a tune, if the stone is already in YourPersonalPlayList, wait until IsDistanceBetweenThingsUnder(Me, hero, 35) and IsCameraPosOnScreen(Me.GetPos()), then relight it: a MARKTELEPORTER "StonesEffect" 1 above the stone, pushed to EffectList.
  - After that, each time the hero strikes the stone (MsgIsHitBy hero, or any special ability except Heal Life) and it is not yet in the list:
    - the speak marker sings TEXT_QST_060_NAME_A..D;
    - the stone is appended and CurrentPlayListIndex goes up by one;
    - a new effect is added.
- Shared headers: engine/CV_SingingStonesScript.h (the existing CSINGINGSTONE opt-in) and engine/CGameScriptInterfaceBase.h. No header change.
- Line 2 is an Inline-budget line for the lever:
  - `#pragma inline_depth(0)` covers the first loop's camera wait and its terminate checks.
  - Inside it, retail calls ~CScriptThing 0x004AA840 out of line, both for the speak marker on exit and for the effect temporary.
  - Everywhere else, retail expands push_back and ~CScriptThing.
- Two existing STLport opt-ins, FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 and FABLE_STLP_OUTOFLINE_UNINIT_FILL_N, make the copy of vector<CScriptThing>::_M_insert_overflow emitted by the inline push_back equal retail 0x008AD5F0 (272 B, RELOCATION_MATCH). Its __fastcall helpers are the spellings already bound.
  - Declaring _M_insert_overflow only, as 0x00DF5000 does, moves one byte local (0x12 instead of 0x13).

## Landing
- Queue subject: `land: MC2_SS_1, the singing stone's entity thread gets its body, 1 row (missing-code kit MC2_SS_1)`
- Body: `Adds NScript::CV_SingingStonesScript::CSingingStone::Main 0x00ED3370 (Ego_r, vtable slot 1): the reload relight and the strike-to-append loop of the Witchwood singing stones, RELOCATION_MATCH with a passing test. One inline_depth(0) region reproduces retail's out-of-line ~CScriptThing / push_back in the first loop; the inline push_back's _M_insert_overflow copy is object-equal to retail 0x008AD5F0.`
