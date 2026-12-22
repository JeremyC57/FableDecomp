# PKCTR_FINDKEY: PKCTRArray::FindKeyIndex, unit with FindByKey

## Names
- 00c32220 ?FindKeyIndex@PKCTRArray@@QBEHPBVCTypedListBase@@PBXPAH@Z. DESCRIPTIVE (libpk is in no PDB). engine header libpk/PKCTRArray.h already declares it at this address, beside its twin FindValueIndex 00c32160 (sheet PKCTR, SR11).

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00c32220 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PKCTR_FINDKEY/src/00c32220.cpp): the unit owner, on libpk/PKCTRArray.h (form of SR11/recipes/pk_00c32160.cpp); new self.
- 00c324b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PKCTR_FINDKEY/src/00c324b0.cpp): thin row of 00c32220.

## Settled: do not decide again
- Same method as sheet PKCTR; the two units stay apart because their rows have no call between them. If A prefers one unit for PKCTRArray.cpp, append both functions to the PKCTR owner in address order.

## Read or inferred
- Read: both rows, the header, SR11's sheet and recipe.

STATUS: READY TO TRY (compile the owner; the same text form matched for 00c32160)
