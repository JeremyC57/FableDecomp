# PB1_MAPRESP_1: Two self rows take their symbol-map / PDB spellings (both PDB sets), which their landed callers already bind

PB1 link-first hand kit (PDB-named rows, groups 1-2). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/PB1_MAPRESP_1.tsv`, `logs/edits.patch`). Built at b5854b9d4c. Pre-check at ca5d725392: `KIT_PB1_MAPRESP_1_PRECHECK_PASS` (`logs/precheck.log`); the full gate runs once, at landing.

**Rows (2).** 0x006AF1E0 `??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z` (was `??RCMessageEventFilter_IsOriginatedByThing@@QAE_NPAVCMessageEvent@@@Z`), 0x007E3930 `?TransferOut@?$CPersistTraits@VCDefString@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABVCDefString@@@Z` (was `?TransferOut@?$CPersistTraits@VCDefString@@@@QAEXPAVCPersistContext@@PAVCCharString@@PBVCDefString@@@Z`).

**Headers.** none.

**Source of the names.** GEN3's map check (P1/P2 tier, both PDB sets, no twin, no Dinkumware, not ??_G, not owned) at HEAD; each spelling is also what the landed callers bind (curbind).
**Edits.** 0x007E3930: pointer parameters become the PDB's references (same code). 0x006AF1E0: ported onto the shared engine/CMessageEventFilters.h class (both PDB complete types; operator() declared out of line under FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29 and defined by the row as `event.TargetUID == UID`, grade MATCH); the row-local model is retired. Ego_r.pdb's CMessageEvent layout (TargetUID at +0x28) matches the compared words.
**Row-local models.** LOCAL_MODEL_CLEANUP.tsv lists any model of a shared-header class the decls-only row carries (owner decision b8b2bf130d).
**Held after gating (residue):** 0x005CC6C0 (gate 3d: its old TransferOut spelling is still defined by 0x0057F78F, 0x006C78F0 and 0x00755A30), 0x0040E1E0 (gate 3c: CPersistContext::GetDefaultVal<CCharString> copies in 0x0047F58B and 0x00597228 differ), 0x0064CC11 (gate 3c: 0x0065431D strongly defines CStatBase's constructor).
**Not in this kit from the map list:** 0x007461C0 / 0x008ABDF0 (LF22 claims), the anonymous-namespace rows 0x0055ECB0, 0x006D7640, 0x008D48F0..0x008D4C10 (the held filter-type family), and 0x00477428, 0x0049B8D0, 0x004AC2C0, 0x004D7A76, 0x00560BB0, 0x00594A08, 0x00617BB0, 0x006698D0, 0x0066E5A0, 0x0073D860, 0x00762440, 0x00783090, 0x00783110, 0x0084B010 (ports: STLport arity, binder copies that differ, virtual dtor, signature models), still claimed for PB1's next kits.

**Link items cleared (2).** each self now defines the spelling its callers bind (wrong bindings fixed).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 006af1e0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Two self rows take their symbol-map / PDB spellings (both PDB sets), which their landed callers already bind, 2 rows, 1 tracker move (PB1 kit PB1_MAPRESP_1)`
- Body: `Two functions (a persist-trait writer and a message-event target filter) take their PDB names, which their callers already use. Built at b5854b9d4c: 1 tracker move expected (EXPECTED_MOVES.tsv).`
