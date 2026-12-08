# BEH66 run uAF (land_scripted, PRIORITY beh65): 0x00739DB0 onto its PDB name ??1CAnimFilterOfGroup@@UAE@XZ (catalog relabel + self respell + port)
| row | old self (made-up) | new self | sets |
|---|---|---|---|
| 0x00739DB0 | ??1CAnimFilterNamed_00739db0@@QAE@XZ (row-local novtable model, catalog CAnimFilterNamed_00739db0::~CAnimFilterNamed_00739db0) | ??1CAnimFilterOfGroup@@UAE@XZ | FableWin 0x01DD3590 (one PDB) |
- The queue line: "0x0073FD80 now binds it as ??1CAnimFilterOfGroup@@UAE@XZ: check the PDB sets and relabel / respell". PDB sets: FableWin only (Ego_r has ??_G / ??R / Clone of the
  class, no ??1: inlined). The spelling is already bound here by 0x008C37C0 (and named by 0x0073FD80's object).
- Body = CAnimFilterOfGroup's implicit destructor (Ego_r: CCharString Group +4, GroupCRC +8, : CAnimFilterBase with a virtual inline destructor): ~CCharString on +4, then the
  base's vtable store, no own vtable store. Model: engine/CAnimFilterOfGroup.h's INLINE_CTOR branch (implicit dtor, as the landed users 0x0073FC10 / 0x0073FCE0 compile it), emitted
  pick-any by the NF542 `inline_depth(0)` helper (`Fidelity: scaffolding, not retail`; a qualified `->CAnimFilterOfGroup::~CAnimFilterOfGroup()`, which names ??1, not ??_G).
## Gates
- vland --recheck-landed strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN (oracle name relabelled; logs/vland_s1.log). HEAD: SHARED_HEADER_AVAILABLE CAnimFilterBase.
- pk_all (main HEAD / post): EQ 2 / NEQ 0 / NOADDR 2 both. Its 4 COMDATs (??1CAnimFilterBase, ??_7CAnimFilterBase, ??_GCAnimFilterBase, the leaf) are byte-and-reloc IDENTICAL to the
  copies landed 0x0073FC10's TU emits (logs/comdatcmp_vs_0073fc10.txt; ??_GCAnimFilterBase is EQ_AMBIG in pk: EQ 0x00834CD0, NEQ 0x00429A45, exactly as in the landed object).
- Definers census: no landed source defines ~CAnimFilterOfGroup (only declarations + the header's implicit COMDAT); the old made-up name is referenced by no other source.
  Link (logs/LINK_census.txt, with the GoodsStand / PlateStand units and 0x008C37C0): no LNK2005 on either ??1 (only the HEAD Option S ctor pair of uCG).
- T3: nf303 line 522 (0x00739DB0, "port (census)": the stand-in binders DestructMember_00739db0 (0x0073ED20) / DestructSecondMember (0x00741490)) is set aside for pre / land
  and restored unchanged (R47-2 / R58-2): its remaining work, those two binders, is untouched (T3_SETASIDE.tsv). land_check pre (no-claim, T3PORT=00739db0:nf303): PASS.
- Tracker: no move (0x00739DB0 stays split_fixable: the two made-up binder spellings remain). Witness: 1 / 1 RELOCATION_MATCH, 0 miss.
- vtgate2 (logs/vtgate2.txt): the one BAD line is the ??_ECAnimFilterBase pick-any note (NF532-4, as uJF). pk column 2: ??_GCAnimFilterBase EQ_AMBIG (EQ 0x00834CD0, NEQ 0x00429A45),
  symeq 2bac4ed7ec7e = landed 0x0073FC10's copy. Gained COMDATs (evidence/SYMEQ_pickany.txt): 3 symeq-identical to 0x0073FC10's object, plus the TU-local helper.
- RULINGS_NEEDED RN66-3 (the T3 set-aside).
## Table lines
- None. relabel.tsv: CAnimFilterOfGroup / ~CAnimFilterOfGroup. No header edited, no descriptive line. Test: HEAD's (unchanged).
