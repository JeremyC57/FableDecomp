# b12a12 (NFB11) -- account B's acctB_b12a12 queue lines (9)

All nine rows are A rows, and none is in UNMATCHED_ROWS. orig/ equals the main checkout and $W (18 files). No B row is touched.
Worktree note: $W is older than main for 13 headers (B's 0x00502E90 opt-ins, shape, ambcube). Grading therefore used an overlay of main's
current versions of those headers (x/mainhdr, unchanged copies; HOV). This run changes no header, so it has no HEADERS/.

| address | old self | new self | basis |
|---|---|---|---|
| 0x00512210 | ?AssignTarget_00512210@CClass_00512210@@QAEXPAVCBaseObject@@@Z | ?SetHomeBuilding@CThingAICreature@@QAEXPAVCThingBuilding@@@Z | Ego_r + FableWin |
| 0x00512260 | ?AssignTarget_00512260@CClass_00512260@@... | ?SetWorkBuilding@CThingAICreature@@QAEXPAVCThingBuilding@@@Z | Ego_r + FableWin |
| 0x005122B0 | ?AssignTarget_005122b0@CClass_005122b0@@... | ?SetFatherCreature@CThingAICreature@@QAEXPAV1@@Z | Ego_r + FableWin |
| 0x00512300 | ?AssignTarget_00512300@CClass_00512300@@... | ?SetMotherCreature@CThingAICreature@@QAEXPAV1@@Z | Ego_r + FableWin |
| 0x00512350 | ?AssignTarget_00512350@CClass_00512350@@... | ?SetSpouseCreature@CThingAICreature@@QAEXPAV1@@Z | Ego_r + FableWin |
| 0x004AC4B0 | ?push_back@?$list@PAVCUnprovenElement_004ac4b0@@... | ?push_back@?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@QAEXABQAVCThingAICreature@@@Z | one PDB (FableWin) |
| 0x005131D0 | ??$random_shuffle@PAPAVCUnprovenElement_005131d0@@@std@@YIX... | ??$random_shuffle@PAPAVCThingAICreature@@@std@@YIXPAPAVCThingAICreature@@0@Z | descriptive STLport instance (DESCRIPTIVE_NAMES) |
| 0x005143E0 | unchanged (?size@?$list@PAVCThingAICreature@@...QBEIXZ) | manifest label CGuiControlTreePane::SortTreeRecursively -> std::list<...>::size | one PDB; relabel only |
| 0x0051B720 | unchanged (??1?$map@PAVCThingBuilding@@...) | manifest label CRetailTree_erase00519970::~... -> std::map<...>::~map | one PDB; relabel only |

leaf_given: each changed row's SELF_SYMBOLS line carries the full new self. The HEAD Leaf lines were partial or stand-in spellings
(`// Leaf: AssignTarget_00512210`-style, `?push_back@?$list@PAVCUnprovenElement_004ac4b0@@`, `??$random_shuffle@PAPAVCUnprovenElement_005131d0@@`).

## Ports
- The five setters: B's engine/CThingAICreature.h FABLE_RETAIL_CTHINGAICREATURE_RELATIONS inline members. An emission helper
  (`&CThingAICreature::SetX`) makes VC7.1 emit the out-of-line COMDAT that retail keeps. This replaces the stand-in CClass_ / local
  CBaseIntelligentPointer model; HEAD strict was HEADER_POLICY (shared CIntelligentPointer), and HEAD vtgate2 was BAD (stand-in vtable).
  New: strict and non-strict RELOCATION_MATCH PASS, vtgate2 OK, pk_all CIntelligentPointer<T> ctor / op= copies EQ.
- 0x004AC4B0: stlport/fable_containers.h FABLE_RETAIL_STLP_LIST + _LIST_PUSHBACK_NOINLINE, explicit instantiation (was a local list model).
- 0x005131D0: FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG + _BODY (B12B run 6), explicit __fastcall instantiation; the /Gr flag line is dropped.
- 0x005143E0 / 0x0051B720: sources unchanged (already the PDB spellings); in the run only to witness relabel.tsv.

## Table lines and B's 0x00502E90 lines
TABLE_CHANGES / HAND_TABLE_CHANGES: none. B's 0x00502E90 binds SetSpouseCreature 00512350, SetFatherCreature 005122b0,
SetMotherCreature 00512300, random_shuffle<CThingAICreature**> 005131d0 and list::size 005143e0. After this run each of those lines equals
its target's self, so B's lines become agreeing witnesses and none needs to change. The same holds for B's 0x00730070
(SetHomeBuilding / SetWorkBuilding) and 0x006C6040's push_back line.
Still outstanding (not in this run): 0x00512210 is also bound as `?SetHome@CThingAICreature@@QAEXPAVCThing@@@Z` (006c0fd0
CTCBuyableHouse::Evict) and `?AssignHomeBuilding@CThing_Retail@@QAEXPAU1@@Z` (00892e30 CGameScriptInterface::SetThingHomeBuilding).
0x00512260 is also bound as `?SetWorkplace@CThingAICreature@@QAEXPAVCThing@@@Z` (006c0fd0). Those binders need ports (DEBT D-NFB11-2).

## T3 nf303 (0x00512210 / 0x00512260): coordinator decision
The nf303 lines name the two rows because of those binder lines. This run fixes the rows' selves, not the binders, so it does NOT claim to
resolve nf303 (T3_PULL.tsv is empty):
- evidence/land_check_rest.txt: plain lcrest holds 00512210 / 00512260.
- evidence/land_check_rest_REL_nf303.txt: with REL=nf303 every other stage passes.
Either release nf303 for these two rows (the self respell is independent of the binder debt), or land the other seven and hold these
two (RULINGS R-NFB11-2).

## Gates
RELOCATION_MATCH / MATCH PASS x9, strict and non-strict, in runwork and in the after sandbox. relsym 0 problems. pk_all: no NEQ. ppcheck
same; vtgate2 / vtmi OK x9 (new). Purity genuine x9. HEAD behaviour tests PASS. Tracker (EXPECTED_MOVES.tsv): 004ac4b0 -> agree_pdb;
005122b0 / 00512300 / 00512350 standin -> agree_pdb; 005131d0 -> agree_descriptive. 00512210 / 00512260 do not move (the binder debt).

## Re-hand-back (after the NF532-4 revert)
The lander's post pk stage rejected 0x005122B0 / 0x00512300 / 0x00512350. Each object emitted
`??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z` (bound to 0x004D6931 through the vftable witness) in the speed form: 30 bytes,
ending `add esp,4`. Retail and every landed copy use the size form: 28 bytes, ending `pop ecx`, symeq 269c1e96a360.
Fix: the three setter rows now follow the landed 0x006C6990 (lines 80-85). The default constructor
`CIntelligentPointer<CThingAICreature>::CIntelligentPointer()` is specialised inline and explicitly instantiated under
`#pragma optimize("s",on)`, then `("t",on)` is restored before the emission helper. That ctor's copy is pk_all EQ at 0x004D67E3.
evidence/SYMEQ_G.txt checks the deleting destructor in the new ns / st and after ns / st objects:
- 005122b0 / 00512300 / 00512350: `??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z` = 269c1e96a360 (11 insns), in all four object sets.
- 00512210 / 00512260 emit only `??_G?$CIntelligentPointer@VCThingBuilding@@@@UAEPAXI@Z` (03ac7e9d4ed9). That is the speed form
  `push esi ... push esi; call free; add esp,4 ...`, the same as retail 0x0050F3A0 (bound as the ??_E of that type), so it is left unchanged.
Re-grade: RELOCATION_MATCH / MATCH PASS x9, strict and non-strict, in runwork and in the after sandbox. relsym 0; pk_all no NEQ; ppcheck
same; vtgate2 OK x9; purity genuine x9. lcrest with REL=nf303 (ruling R-NFB11-2) PASS. EXPECTED_MOVES "from" values corrected to the
observed values: split_fixable for 005122b0 / 00512300 / 00512350, split_unknown for 005131d0.
