# POOLEDRESOURCE: CPooledResource::Deactivate

## Names
- 00c26580 ?Deactivate@CPooledResource@@QAEXPAUCSoundEventManager@@@Z (right at HEAD). Descriptive name with three landed binders (00c12460 00c12520 00c265b0) and libpk/CPooledResource.h. Self right.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00c123b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/POOLEDRESOURCE/src/00c123b0.cpp): the stand-in listener is CPooledResource (libpk header).
- 00c12140 (draft, NOT compiled: /opt/fable_lane/sr/sheets/POOLEDRESOURCE/src/00c12140.cpp): the stand-in item is CPooledResource; its +0x20 member is m_pBank.

## Settled: do not decide again
- m_pBank offset: vptr 4 + three longs + four words = +0x20, the member the row clears.

## Read or inferred
- Read: sources, header, SR12's recipes.
- Inferred: nothing.

STATUS: READY
