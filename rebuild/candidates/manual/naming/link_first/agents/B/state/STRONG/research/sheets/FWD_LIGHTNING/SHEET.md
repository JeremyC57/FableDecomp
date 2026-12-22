# FWD_LIGHTNING: CCountedPointer<CTCLightningNode::CLightningBranch>, destructor and ReleaseData
(SR17, reading only: nothing compiled. Drafts are NOT compiled.)

## Names
- 004da6f7 ??1?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@QAE@XZ: FableWin 01C3FE14 (one PDB name set); the caller 007f2dc0 binds it.
- 004d799a ?ReleaseData@?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@QAEXXZ: FableWin 01C43B66 (one PDB name set). 004da6f7 jumps to it, and its other user 004dfc27 is called by 007f47f0, _M_insert_overflow of this type's vector.

## Rows to edit (2, and up to 4 definers)
- 004da6f7, 004d799a: drafts/. Same pair and same form as the landed 00429c53 / 004291de (CComponent). Claim 004d799a.
- Then compare the copies in 007f2dc0, 007f3ce0, 007f3e90, 007f47f0 (compare.tsv). They are /O2 rows, the homes are size code: expect a difference.
  For those that differ: drafts/CTCLightningNode.h.add.txt, an opt-in that gives the copies the size bodies. Not declaration only: retail expands the release inside 007f3ce0 and 007f3e90.

## Settled: do not decide again
- 004d799a stays size code (44 bytes, Data zeroed before Info), 004da6f7 is one jmp.

## Other sheets
- HDR_COUNTED (kit B_SH_DANGERSTATUS) has 004da6f7 as "speed" and without 004d799a. This sheet replaces that row; the rest of HDR_COUNTED is unaffected. Do not run both.
- LIGHTNINGBRANCH edits 007f47f0 and the home 004dfc27 (callee of the first: 004d799a). Land one after the other; the later one takes the new name of 004d799a.

## Follow-ups, not in this kit
- 004dbee7 and 004dfc27 bind 004d799a under two stand-in names (tables.tsv: they stay until those rows are edited).

## Read or inferred
- Read: retail bytes, header text, landed pair, name sets. Inferred: the mode of the four copies, and that the opt-in leaves the four leaves alone (NF352 saw a destructor specialisation move one).
- A header between the head pragma and the instantiation may end with optimize("", on); then the instance comes out as speed code. 004291de solved that with the pragma after the includes. That is a trailing size pragma: ask before using it.

STATUS: READY TO TRY (compile the two homes, then compare.tsv)
