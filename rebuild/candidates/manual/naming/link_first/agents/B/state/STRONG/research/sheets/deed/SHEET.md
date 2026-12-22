# deed

## Names
- 006c5310 CPersistTraits<COpinionDeed*>::TransferBinaryOut(CDataOutputStream&, COpinionDeed*&): Ego_r 006fc720 + FableWin 01f37ab0. The landed self has pointer parameters.
- 006c88d0 CPersistTraits<COpinionDeed*>::TransferBinaryIn(CMemoryDataInputStream&, COpinionDeed*&): Ego_r 006ff900 + FableWin 01f37eb0. The landed self has pointer parameters.

## Rows to edit: one Option S unit, owner 006c5310 (symbols: rows.tsv)
- 006c5310: SR9's recipe: both home bodies and the two GFSerialiseVector instantiations. It stays strong.
- 006c88d0, 006c7ba0, 006c9e40: thin rows, drafts/<addr>.cpp (Leaf line + #include of the owner). The two callers' selves take the full std::allocator spelling (both PDBs).
- 006c9ee0 binds both callers by the new spelling already: no edit.

## Settled: do not decide again
- Parents first: the owner holds strong copies of 006c88d0 only, and that row becomes thin in the same kit. No declaration kit is needed (BUILD_NOTES line 74).
- The unit holds a pick-any copy of 0040fe60 (CPersistTraits<long>::TransferBinaryIn), which is strong and wrongly named today. It becomes pick-any and gets its name in the sheet scalar_readers. This kit lands after it.
- 006c9d50 (vector resize) is respelt to the FableWin name.
- FABLE_RETAIL_CDATAINPUTSTREAM_READ3DVECTOR in the recipe is read by no header: leave the line out.

## Read or inferred
- Read: the four recipe objects (all four functions equal retail in each), bindings, PDB lists. Not measured: the thin files; they add no code.

STATUS: WAITS (for the scalar_readers kit that makes 0040fe60 pick-any); then READY
