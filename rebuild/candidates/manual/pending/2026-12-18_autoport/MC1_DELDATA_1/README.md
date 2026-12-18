# Kit MC1_DELDATA_1: 5 new rows, CCountedPointer<T>::DeleteData instantiations (missing-code round, MC1)

Producer MC1 (missing-code inventory, 2026-12-18). Base commit 2351e9677b (origin/FullDecomp). Gated in a clean clone by the shared
`coordinator/kit/land_check.sh`: `logs/land_check.log`, last line `KIT_MC1_DELDATA_1_GATES_PASS`. Nothing committed.

## What the kit does
- **5 new manifest functions** (NEW_ROWS `manifest = add`, BOUNDS.tsv, LABELS.tsv, SELF_SYMBOLS.tsv): the static `__fastcall`
  `CCountedPointer<T>::DeleteData(void*)` of five classes, each referenced only by its class's landed `CCountedPointer<T>` code
  (cited per row in LABELS.tsv) and absent from the manifest until now (referenced code in the missing-code inventory).
- Each row emits the member by explicit instantiation, `template void FABLE_FASTCALL CCountedPointer<T>::DeleteData(void*);`, on
  `engine/CCountedPointer.h`, with the class model its landed neighbour uses: **5 MATCH**, tests PASS.
- Names: each spelling `?DeleteData@?$CCountedPointer@V...@@@@SIXPAX@Z` is a FableWin.pdb public; Ego_r.pdb and Ego_d carry no line for
  these instantiations, so each is a **one-PDB name** used as proven (owner rule 2026-11-30); no descriptive names.

| address | bytes | T | build |
|---|---:|---|---|
| 0x0041901D | 11 | CLUA | size-mode TU (unaligned start, as the landed ReleaseData 0x004190B6); polymorphic delete |
| 0x008C2D70 | 11 | NCreatureMode::CModeJackOfBladesFlash | /O2, engine/CThing.h first, then the NCreatureMode header |
| 0x008C57E0 | 11 | NCreatureMode::CModeScorpionKingTailPlunge | /O2, local NCreatureMode model |
| 0x008C57F0 | 11 | NCreatureMode::CModeScorpionKingVulnerable | /O2, as 0x008C2D70 |
| 0x00A3A2F0 | 11 | CWADBankStateBlock | /O2, `FABLE_RETAIL_WAD_ADD_FILE_PASS24` |

## Held back (not in this kit)
- 0x0065D2DF DeleteData<CVillageTaskCarryCrate> and 0x0065700A DeleteData<NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounter>
  grade MATCH / RELOCATION_MATCH alone, but step 6b stops on them: the landed objects 0x00659C7E (CTCVillage::AddCrateTasksFromAndTo)
  and 0x0064FA0F (CDrawQuestInfo::AddCounter) emit DIFFERENT code-referenced pick-any copies of the same symbols (non-polymorphic /
  inline-delete class models). They need those owners ported to the polymorphic models first; left for a follow-up kit.

## Gate notes
- Tracker: 0 moves (EXPECTED_MOVES is the header only). pk_all: EQ 0, NOADDR 0, NEQ 0; no pick-any copies gained.
- Step 6b: every landed pick-any copy of the five new selves is comdat_cmp IDENTICAL (5 COMDAT_CMP files, all equal).
- vtgate2: no row emits a vftable. Link: 0 LNK2005. GAPS.tsv adds nothing.
- The tests are self-contained C++98 models (delete through the pointer when non-null).

## Landing
- Queue subject: `land: MC1_DELDATA_1, five CCountedPointer<T>::DeleteData instantiations get manifest rows and byte-matching sources, 5 rows (missing-code kit MC1_DELDATA_1)`
- Body: `The five static DeleteData members (CLUA, three NCreatureMode modes, CWADBankStateBlock) are referenced by landed CCountedPointer code but had no manifest line. Each row emits the member by explicit instantiation on engine/CCountedPointer.h with its neighbour's class model under the FableWin.pdb spelling (one PDB): 5 MATCH, tests PASS, 0 tracker moves, every landed pick-any copy IDENTICAL.`
