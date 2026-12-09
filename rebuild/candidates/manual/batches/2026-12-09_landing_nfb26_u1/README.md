# Landing nfb26_u1 (2026-12-09, account A, agent NFB26)

SalSw base-voice unit U1, 20 rows: 0x00C59BA0 0x00C596A0 0x00C3E4B0 0x00C596C0 0x00C3F3D0 0x00C3F470 0x012151E0 0x00C59710
0x00C5A1F0 0x00C3F490 0x00C3F5A0 0x01215200 0x01215208 0x00C5B1A0 0x00C72600 0x00C55130 0x01216160 0x01216168 0x00C3F620 0x00C3F0B0.

## What changed
- Ten rows take GameCODA class names: `??0CSalBaseVoice`, `??1CSalBaseVoice` (+ `??_G`), `?Release@CSalBaseVoice`,
  `?Release@CSalSwBaseVoice`, `??1CSalSwBaseVoice` (+ `??_G`), `??1CSalSw3DVoice` (+ `??_E`), `??1CSalSwVoice`. Five EH funclets follow their parents.
- 0x00C596A0 / 0x00C3E4B0 / 0x00C596C0 become thin rows of the natural TU 0x00C59BA0 (selves unchanged).
- 0x00C5B1A0 and 0x00C72600 keep their selves; only the base-constructor callee is ported (R-NFB24-1).
- Headers: add-only opt-ins on engine/CSalBaseVoice.h, CSalSwBuffer.h, CSalSwVoice.h. engine/CSalVoice.h loses the
  `FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR` block (R-NFB25-3); its only user was row 0x00C596A0, a row of this run. PPID.txt holds the includer proof.
- Table: 13 stand-in lines deleted, 8 added. Catalog: /EHsc on 0x00C59BA0, 0x00C3F470, 0x00C3F5A0, 0x00C3F620. 13 descriptive lines.

## Rulings (coordinator)
- R-NFB26-1: the three EH-framed destructors and their deleting forms take basis `slot-position (SDK 2.10 fork; body differs)`, as R-NFB25-4 (b).
- R-NFB26-2: forwarders 0x00C564B0 / 0x00C56850 / 0x00C568E0 / 0x00C3F630 stay out; they are implicit derived destructors and go with the U2 classes.
- R-NFB26-3: the T3 header line nf445 (CSalVoice.h PASS22 slot order) is kept and annotated: rows may name SetBuffer / Release through
  CSalVoice.h when they define `FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER` (R-NFB4-1), which gives the retail order. The line stays for the default order.
- The T3 line nf285 0x00C72600 is set aside for the landing and restored byte-identically (the row keeps its stand-in class; F-NFB26-1).

## Left open
- 0x012B8AE0 ends split_unknown: the table keeps `??_7CLandscapeBackgroundTreeNode_00c555e0@@6B@` (witness 0x00C555E0, a U2 row).
- Slot 24 of that table (0x00C54F30) is spelt `?MixBlock@CAudioSource` against the header's `?Mix@CSalSw3DVoice` (F-NFB26-2).
- The derived `??_7C3DAnimationUtil@@6B@ -> 012bee40` line is not added (stand-in class name of a T3 row).
- B rows 0x00C724F0 / 0x00C5B7C0 were regraded read-only by the agent on the after tree: unchanged.

## Landing notes (coordinator)
- First attempt stopped at pre (`stale: no HEAD object for 3 row(s)`): with the new engine/CSalVoice.h installed, HEAD's 0x00C596A0 TU (and its
  two thin rows) cannot compile, because it defines the retired constructor opt-in. Rerun with the old CSalVoice.h through pre and the new one
  installed by a hook before the land step. Rule for later: a header that retires a macro goes in after pre.
- Includer proof (PPID.txt): 140 files, 1 differs ignoring blank lines, HEAD's 0x00C596A0 source, replaced by this run.
- Multi-target table lines 21 -> 20 (one of the deleted stand-in lines was a second target).
- pk stage: 23 findings, all waived after reading them (GATES.txt keeps the FAIL line):
  - 8 x `__ehhandler$??1...` (static, 10 bytes): the same handler is in HEAD's objects under the old function names
    (`__ehhandler$??1CVtable_012B5C10`, `..._012b5c60`, `...CLandscapeBackgroundTreeNode`); a rename, not a new copy.
  - 6 x NOREAD / ADDR_CONFLICT(EQ) on funclet rows (`??1CSalVoice`, `??1CSalSwBuffer`, `??1CSalSwVoice`): EQ at the real address, funclet artefact.
  - 3 x `??1CSalSw3DVoice` EQ_AMBIG: the symbol is EQ at its own address 0x00C55130; the other two targets are its funclet rows
    0x01216160 / 0x01216168, which carry the parent's name (NF532-4 identity waiver, as delobj).
  - 4 x `??_GCSalSw3DVoice@@UAEPAXI@Z` (pick-any, 30 bytes) against 0x00C3F0B0 (87 bytes): 0x00C3F0B0 is `??_E`; VC7.1 emits the scalar form in
    every TU that emits the vftable and the linker's `??_E` alias replaces it. The fold of `??_G` onto `??_E` is the tool's; no table line binds `??_G` there.
  - The witness stage was run alone afterwards: control 16 of 16; one derived add (`??_7C3DAnimationUtil@@6B@ -> 012bee40`) not applied, as above.
