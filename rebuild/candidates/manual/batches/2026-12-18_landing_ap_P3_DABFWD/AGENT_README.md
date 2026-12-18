# Kit P3_DABFWD: NPlayerGui::CDrawAbilityButtonsPC::DrawAbilityList forwarder becomes its PDB override

PLAN6 producer P3 (forwarder-override class units, coordinator-approved). Found by the forwarder survey and checked strictly: the exact derived mangled name is in Ego_r.pdb
and FableWin.pdb, the row is in the derived class's primary vtable, the base vtable holds the target at the same slot, and the row is a one-statement thunk.
Hand probe proven and assembled by `respell_batch.py prep / build --headers`. Kit input: `logs/P3_DABFWD.tsv`. Edits: `logs/edits.patch`.
Built at e418378613. Gated at e418378613: `KIT_P3_DABFWD_GATES_PASS`, 56 s (`logs/gate_P3_DABFWD.log`).

## Row and evidence
- 0x00657220 `?DrawAbilityList@CDrawAbilityButtonsPC@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@M@Z` (protected virtual): vtable 0x0125A7D8 slot 4 ->
  base NPlayerGui::CDrawAbilityButtons::DrawAbilityList 0x0064DB2B (slot 4). It was `extern "C" void CDrawAbilityButtonsPC_DrawAbilityList() { ForwardTarget_0064db2b(); }`.
  It is now the member override calling the base member. VC7.1 emits the same 5-byte `jmp`. leafeq (LEAFEQ.tsv): the member form's object also references `__fltused`.
- Header: no shared header models CDrawAbilityButtonsPC (rebuild/include/engine has none, and other PC rows model it locally). The row includes the shared
  base header engine/NPlayerGui_CDrawAbilityButtons.h, with the same prelude as the base row 0x006571B4 minus its `#pragma optimize`. It declares the derived class
  over that base with only the member it defines. The override adds no slot. No header edits.
- 0x0064DB2B: self already PDB-spelt; 0x00657220 was its last stand-in binder.

## Tracker moves (EXPECTED_MOVES.tsv, the build's tracker check matches)
2: 0x00657220 agree_unverified -> agree_pdb; 0x0064DB2B split_fixable -> agree_pdb. DECISIONS.tsv: 2 lines, PDB. 0x00657220 takes lane TRUTH (decisions_check label) and 0x0064DB2B lane B.

## Landing
- Queue subject: land: the CDrawAbilityButtonsPC DrawAbilityList forwarder takes its PDB override name over the shared base header, closing CDrawAbilityButtons::DrawAbilityList, 2 tracker moves (kit P3_DABFWD)
- Body: NPlayerGui::CDrawAbilityButtonsPC::DrawAbilityList (0x00657220, vtable 0x0125A7D8 slot 4) was a free extern C forwarder to a ForwardTarget placeholder; it is now the protected member override calling NPlayerGui::CDrawAbilityButtons::DrawAbilityList (same 5-byte jmp), with the derived class declared over the shared base header. Built at e418378613: 1 agree_unverified -> agree_pdb, 1 split_fixable -> agree_pdb.
