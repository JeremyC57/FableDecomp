# NF564 landing (2026-12-01): three reissue units (TransferVector<EOpinionAttitudeType>, GetAllThings with its NEQ emitter, CreatureGeneratorSetFamily)

The hand-back is in `pending/2026-12-01_nf564_handback/`. Rulings RN564-1..3 are in BRIEF_NF_BATCH.md.
5 rows; agree_pdb 32,611 -> 32,615 (5 status moves; 0x004720C3, 0x0048D400, 0x004E24BA narrow).

## Units
- **004720c3:** 0x004720C3 takes the one-argument `TransferVector<EOpinionAttitudeType>` header spelling (a registered best guess,
  descriptive_names.tsv: the PDBs have only the two-argument form; body = 0x00466A47 TransferVector<long> instruction for instruction)
  and binds 0x00472123 / 0x004720F1 by their PDB instance spellings (0x004720F1's is FableWin's, one PDB); 0x0067CDB0
  (CBlurredAttitudesDef::Transfer) binds it. Two stand-in lines deleted; nf291 0x00472123 closed.
- **0048d400:** the GetAllThings<CThing, vector<CThing*>, CThingFilter_HasTC> instance lands with its NEQ emitter 0x00501450 re-formed
  (its copy now reads EQ at 0x0048D400; the two other emitters 0x006C6040 / 0x008A7F60 read EQ, coordinator census of 51 candidate
  objects). 0x00501450 keeps two leaf-referenced NEQ set<CCharString> copies identical to HEAD's object (RN564-2 debt). The
  PeekAllThings line is re-witnessed to 0x004ACF90 (HAND).
- **008a9020:** CGameScriptInterface::CreatureGeneratorSetFamily on CArray<CDefIndex>, binding 0x004E24BA's std operator= and
  0x007CA160's push_back by their selves.

## Pulled at landing
0x00960760 (RN564-1): its nf88 helper left `?WorldOf@CTCBaseWorldAccess@?A0x...` defined in the object; F564-1 (HP34) goes first.
Held at hand-back: the CDiskFileWin32 unit (F564-2 / F564-3; the three plain self respells are NF566's), 0x00934920 / 0x00935040
(F564-7); header lane 0x00932990 / 0x00933250 (F564-4, HP34). See HOLDS.tsv.

After the run the witness stage derived two self-equal leaf pairs (0x0067CDB0 -> 0x004720C3 TransferVector, 0x004720C3 -> 0x00472123
GFSerialiseVectorBinaryIn); they were applied afterwards (DERIVED_LEAF_ADDS.tsv; tracker re-run: 0 moves).
