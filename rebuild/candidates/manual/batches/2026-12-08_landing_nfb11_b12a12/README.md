# Landing nfb11_b12a12 (2026-12-08): account B's acctB_b12a12 (CThingAICreature setters, list / random_shuffle respells)

Agent NFB11 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB11.md`), coordinator account A. Agent README: AGENT_README.md (the table of the
nine selves and their PDB basis).

## Rows (9, all A rows, none in UNMATCHED_ROWS)
- **0x00512210 / 0x00512260 / 0x005122B0 / 0x00512300 / 0x00512350:** AssignTarget stand-ins respelt to CThingAICreature::SetHomeBuilding /
  SetWorkBuilding / SetFatherCreature / SetMotherCreature / SetSpouseCreature (Ego_r + FableWin). They are ported onto B's
  engine/CThingAICreature.h FABLE_RETAIL_CTHINGAICREATURE_RELATIONS.
- **0x004AC4B0:** list<CThingAICreature*>::push_back (one PDB, FableWin).
- **0x005131D0:** random_shuffle<CThingAICreature**>. Descriptive STLport instance; its descriptive_names line is added.
- **0x005143E0 / 0x0051B720:** relabel only.

Each row's change is the same:
- B's 0x00502E90, 0x00730070 and 0x006C6040 binding lines now equal their targets' selves.
- No table change.

## First attempt reverted
The first landing of this run was reverted before commit:
- Post pk found NF532-4 NEQ gained copies of `??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z` in 0x005122B0 / 0x00512300 / 0x00512350.
- Those copies were the speed form, 30 B. Retail at 0x004D6931 and the landed copies are the size form, 28 B.
- The agent's own pk read NOADDR, because the address only binds once the new vftable is witnessed after landing (GOTCHAS).

The fixed run instantiates the CIntelligentPointer<CThingAICreature> default ctor under `optimize("s")` and then restores ("t"), the landed
0x006C6990 form. symeq is 269c1e96a360 in every new object and in the landed objects (SYMEQ_G.txt).

## Coordinator rulings
- **R-NFB11-2:** T3 nf303's lines for 0x00512210 / 0x00512260 name those rows for their stand-in binder lines (0x006C0FD0 CTCBuyableHouse::Evict;
  0x00892E30 CGameScriptInterface::SetThingHomeBuilding).
  - The self respell is independent of that binder debt, so nf303 is released for this run: the two lines were set aside during the landing
    (aside.json) and restored byte-identically.
  - The binder ports stay open as DEBT D-NFB11-2.
- **Re-witness control is vacuous (accepted).** Its one table line is 0x0051B720's self-witness binding, unchanged since HEAD. Rows with a
  missing pair: 0 of 9.

## Gates
- pre PASS; lander 9 landed / 0 held.
- Tracker: exactly the 5 expected moves (agree_pdb 34,235):
  - 0x004AC4B0 / 0x005122B0 / 0x00512300 / 0x00512350 -> agree_pdb;
  - 0x005131D0 -> agree_descriptive.
- pk_all OK (0 NEQ).
- reloc_bindings: 0 / 0 / 0.
