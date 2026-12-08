# BEH68 run uMB (land_scripted, PRIORITY beh68 RN67-3): 0x00739E20 ~CModeBase re-ported to the pick-any form (uLS style)
| row | self (unchanged) | form |
|---|---|---|
| 0x00739E20 | ??1CModeBase@CTCCreatureModeManager@@UAE@XZ | the strong out-of-line row on a row-local CModeBase / CAnimFilterOfGroup / CCharString model becomes the pick-any copy of engine/CTCCreatureModeManager.h's inline destructor (FABLE_RETAIL_CMODEBASE_INLINE_DTOR, typed WeaponBasedFilter of DRAGONBASE_LIFETIME_PASS29, CMODEBASE_VIRTUALS so the emitted ??_7CModeBase has retail's 12 slots), emitted by the NF542 anonymous-namespace `inline_depth(0)` qualified-destructor use (`Fidelity: scaffolding`, as 0x00CDD2F0). A user-defined inline destructor needs no define-first helper (BEH67 uDC probe) |
- Byte probe 26 / 26; COMDAT selection 2 (pick-any) for ??1CModeBase, ??_7CModeBase, ??_GCModeBase; the copy is symeq af26995f6689 with the copies in 0x00743D40 / 0x00744040 (uHB).
- Lands BEFORE uHB.
## Gates
- vland --recheck-landed, strict headers + strict leaf, no overlay: RELOCATION_MATCH + PASS (HEAD's test), no WARN.
- pk_all against main HEAD: EQ 3 / NEQ 0 (??1CAnimFilterOfGroup 0x00739DB0 EQ; ??_GCAnimFilterBase EQ_AMBIG, symeq 2bac4ed7ec7e = HEAD's landed copy, RN67-2 form). ??_GCModeBase and
  ??1CAnimFilterBase NOADDR.
- vtgate2: ??_7CModeBase 12 / 12 OK; the only BAD line is the ??_ECAnimFilterBase note of the waived copy.
- Link census (uHB's logs/LINK_census.txt, POST_uMB_only): HEAD's 3 LNK2005 on ??1CModeBase (0x00743D40 / 0x00863110 / 0x008CC310 against the strong row) go; 7 -> 4; nothing added.
- land_check pre (no-claim): with T3 nf303's 0x00739E20 line in force it HOLDs (`00739e20 T3 nf303`); with the line set aside (T3PORT=00739e20:nf303) PASS. The line asks for
  the made-up `?CModeX_Destruct@@YIXPAX@Z` binder lines at 0x00739E20 (witnesses 0x00868100 / 0x0073FE70 / 0x007408C0 / 0x00740990 / 0x008E36B0 / 0x008E39D0) to be ported,
  which this run does not touch: set it aside for pre / land and restore it unchanged, as RN66-3 did for 0x00739DB0 (T3_SETASIDE.tsv; RULINGS_NEEDED RN68-1).
- wsweep: 0 witnessed. Tracker: no move (0x00739E20 stays split_fixable on the nf303 binder lines).
## Table lines
- none. T3: the nf303 0x00739E20 line is set aside and restored, not answered.
