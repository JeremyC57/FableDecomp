# OBJECTMAP_SCOPE: CObjectMap::GetScope (libpk) and its caller Find

## Names
- 00c19680 ?GetScope@CObjectMap@@QAEPAVCNamedSet@@PAUSScopeRecord@@@Z (right at HEAD). libpk: in no PDB, SDK or string set. DESCRIPTIVE and kept: it says what the body does, and the caller 00c196a0 uses it so.

## Rows to edit (6; symbols and opt-ins: rows.tsv)
- 00c196a0 (recipe: /opt/fable_lane/sr/SR12/recipes/00c196a0.cpp): owner: the landed code with the landed class names of 00c19680 and libpk/CScriptHost.h (CNamedSet). Its strong GetScope then is the home itself.
- 00c19680 (draft, NOT compiled: /opt/fable_lane/sr/sheets/OBJECTMAP_SCOPE/src/00c19680.cpp): thin row on 00c196a0 (Option S).
- 00c11ac0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/OBJECTMAP_SCOPE/src/00c11ac0.cpp): tokens only: the call of 00c196a0 takes the new name.
- 00c19cb0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/OBJECTMAP_SCOPE/src/00c19cb0.cpp): the made-up Find becomes GetScope of the base CObjectMap.
- 00c19d20 (draft, NOT compiled: /opt/fable_lane/sr/sheets/OBJECTMAP_SCOPE/src/00c19d20.cpp): the same.
- 00c19d90 (draft, NOT compiled: /opt/fable_lane/sr/sheets/OBJECTMAP_SCOPE/src/00c19d90.cpp): the same.

## Settled: do not decide again
- Parents first: the owner holds no other strong copy of a landed row.
- GetScope of 00c19680 stays as it is; only the four callers change.

## Read or inferred
- SR12 compiled the owner: both addresses match. The four other drafts are only read, NOT compiled; retail has a plain call in each.
- The casts stand where the made-up Find returned a node type.

STATUS: READY TO TRY (four small drafts). All six rows are claimed.
