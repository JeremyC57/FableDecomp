# CX_D9_SalMixer_1

Base: 8ce7bdabc5f8785d534676a488bbb4ee5a59156b

## Evidence

| Address | Name | Basis | Evidence |
|---|---|---|---|
| 00c58630 | `CSalMixer::MixFrameDiscreteQuad` | style:CSalMixer::MixFrameDiscreteQuad and SDK MixFrameDiscreteStereo integer overload | The integer twin of 00c58520 walks the same channel order, using 8192 and 16384 as the quarter and half gains. The SDK has float and integer stereo overloads. This quad overload is inferred. |
| 00c5e2b0 | `CSalOutputKS::FrameLock` | sdk:GameCODA 2.10 CODAApi.lib SalOutputKS.obj FrameLock | All 14 bytes match the SDK. Slot 7 of 012b914c returns the data field at +0x28 from the selected 0x48-byte packet. |
| 00c5ee20 | `CSalOutputNull::Release` | sdk:GameCODA 2.10 CODAApi.lib SalOutputNull.obj Release | Slot 2 of 012b9174 dispatches to ReleaseBuffer at slot 5. The shared CSalOutputNull declaration and the 00c5eec0 constructor establish the class. |
| 00c5ee60 | `CSalOutputNull::FrameIsReady` | sdk:GameCODA 2.10 CODAApi.lib SalOutputNull.obj FrameIsReady | Slot 6 of 012b9174 polls the written frame count at +0x608 against the limit at +0x604. It returns false on the first full poll. |
| 00c5eeb0 | `CSalOutputNull::FrameUnlock` | sdk:GameCODA 2.10 CODAApi.lib SalOutputNull.obj FrameUnlock | Slot 8 of 012b9174 follows FrameLock and increments the submitted frame count at +0x608. Both the SDK and CSalOutputNull.h use a void pointer. |

## Scope and ownership

The integer mixer and four device methods form one GameCODA module. Five source owners and their five tests use the shared CSalMixer, CSalOutputKS and CSalOutputNull declarations. The only header claim is rebuild/include/engine/CSalMixer.h. Its opt-in FABLE_RETAIL_CSALMIXER_DISCRETE_QUAD adds one nonvirtual overload. The three existing size assertions are pinned to their original line IDs. No layout, vtable slot, flags, public source path or external relocation changes.

## Preflight

* The pending and reservation checks cleared all five names and owner rows. The placeholder check found zero new placeholders in 11 files.
* The initial batch proved nine owner objects. Two deferred fixtures at 00c58520 and 00c5d510 still define the old Clear and MixShortGain methods. The five retained owners exclude those three methods and the directly called MMX kernel. LEFT.tsv includes those exclusions and the related earlier deferrals. None of these old test definitions is waived.
* The header equivalence check reached eleven rows. Only 00c58630 and its test changed when preprocessing. The full staged text of every retained file matches the tested preview.
* The strict header and leaf check gave five MATCH grades with passing tests. All five owner objects passed rename equality. No owner defines a vftable. The batch gained no differing pick-any copy.
* The baseline and replay each have 43 multi-target relocation symbols with no additional address. The replay introduces no new or widened self collision and leaves no descriptive line under a superseded name. The five names are home-only changes. No self is used as a relocation witness.

## Stock verification

`KIT_CX_D9_SALMIXER_1_GATES_PASS` in 1,348 seconds. Five owners passed strict headers, leaf checks and behaviour tests. All five passed OBJEQ_RENAME. The pick-any check found no gained copies, the vftable check found no tables and the strong-definition check found no clashes. Both owner links returned 0 with no duplicate definitions. The tracker confirmed exactly five changes from standin to agree_descriptive and no spelling gains outside EXPECTED_MOVES.tsv. The complete log is in logs/gate.log.

## Landing

Queue subject: `land: Name the SAL quad mixer and four output operations (Codex kit CX_D9_SalMixer_1)`

Body: Add the guarded integer MixFrameDiscreteQuad declaration and name its implementation, the KS frame lock and the null output release, readiness and unlock operations. Five stand-ins move to descriptive agreement. Eight related rows remain deferred in LEFT.tsv.
