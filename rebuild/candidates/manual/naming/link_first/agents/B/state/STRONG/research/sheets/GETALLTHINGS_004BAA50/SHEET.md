# GETALLTHINGS_004BAA50

## Names
- 004baa50 CThingSearchTools::GetAllThings<CThing, list<CThing*>, CThingFilter_HasAnyScriptName>: Ego_r 004be1e0, FableWin 01c6e7b0; its loop calls 006a74f0 (read). Byte twins 004acd70 00617ca0 00618e60 call other filters.

## Rows to edit (rows.tsv has symbols, recipe path and opt-ins)
- 004baa50: new self (class CThingSearchToolsMethods and struct CResultList were stand-ins); strong -> pick-any
- 004b26b0: binds the new name; the row-local CThingList becomes std::list<CThing*>, so its stand-in ??1CThingList copy goes and ~_List_base 004ab490 is bound right

## Header edits (from SR14/recipes/headers.patch; take only these files)
- none

## Settled, do not decide again
- No other landed row defines the new name.
- 004b26b0 is the only retail caller that a landed row binds.

STATUS: READY (both RELOCATION_MATCH, copies IDENTICAL by full.py; gate and behaviour tests not run)
