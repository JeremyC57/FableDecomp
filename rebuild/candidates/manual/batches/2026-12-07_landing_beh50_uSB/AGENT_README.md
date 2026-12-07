# runs/uSB (agent BEH50, 2026-12-07): CModeStandBase `??_G` 0x00863110 (queue PRIORITY beh50; landing beh43 slotscreen ??_E CONFLICT) -- READY pending RULINGS_NEEDED 3

1 row, ACCEPT strict headers + strict leaf (RELOCATION_MATCH + test PASS; logs/vland_s2.log).

- Was the made-up free ?CModeStandBase_scalar_deleting_destructor@@YIPAXPAUCModeStandBase@@HI@Z on a row-local struct; now ??_GCModeStandBase@@UAEPAXI@Z
  (Ego_r.pdb 0x00817850, one PDB, used as proven; FableWin and the RTTI-port dtor label give the slot's ??_E). Slot 0 of the vftable at 0x01276D8C; the body tests
  bit 0 only (scalar). It calls ??1CModeStandBase@@UAE@XZ, bound to 0x0073D860 (witness 0x008C37C0).
- CModeStandBase is abstract in retail: CTCCreatureModeManager::CModeBase::GetType is pure and the vftable's slot 1 is _purecall 0x00BFEA08
  (evidence/vftable_01276D8C.tsv). So the R48-3 helper `new CModeStandBase(other)` does not compile (clang: abstract class). The row copy-constructs a
  concrete derived mode on the shared headers instead, NCreatureMode::CModeSummonerSummon -- the landed 0x008CC310 helper and define block verbatim (BEH42 / BEH43
  uMS2) -- whose implicit copy constructor expands CModeStandBase's, so the object emits ??_7CModeStandBase@@6B@ and this ??_G pick-any. Same object shape as the
  landed 0x008CC310 row; only the Leaf differs. RULINGS_NEEDED 3 asks whether this derived-class helper is acceptable for an abstract base's ??_G.
- pk_all EQ=12 NEQ=0 as pkrun counts it; the full tsv (evidence/pk_lines.tsv) has six EQ_AMBIG lines, each with an equal-length EQ target (??_GCAnimFilterBase
  NEQ vs 0x00429A45 but EQ vs 0x00834CD0; ??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z EQ x4), which count as EQ (R-WFB1-AMBIG; landing beh43 ruling 2,
  the same seven-finding shape for 0x008CC310). symeq: both copies are identical to the landed 0x008CC310 object's (evidence/symeq_vs_008cc310.tsv). vtgate2: CModeStandBase 12/12, CModeBase 12/12, CModeSummonerSummon 12/12, CAnimFilterOfGroup 3/3, CIntelligentPointer<CThing> 1/1 OK; the
  only BAD is ??_7CAnimFilterBase@@6B@ slot 2 (retail 0x0041CCE4 is a /Os copy), the debt landing beh43 ruling 2 (BEH42 ruling 4) already covers for 0x008CC310.
- Relocation symbols: ??3 only. No table line binds the old self. Callers: vftable slot 0 only (evidence/callers_scan.tsv).
- Stock pre: claim hold only; no-claim PASS. EXPECTED_MOVES: rtti_identified -> agree_pdb.
