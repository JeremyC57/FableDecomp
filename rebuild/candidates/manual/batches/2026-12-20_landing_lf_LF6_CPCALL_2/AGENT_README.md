# LF6_CPCALL_2: CCountedPointer<NCameraModes::CBase>::CCountedPointer(CBase*) becomes an explicit instantiation under its PDB spelling, and its caller's stand-in copy becomes the header body

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_CPCALL_2.tsv`, `logs/edits.patch`). Built at 3007be3e42. Gated at 3007be3e42: `KIT_LF6_CPCALL_2_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0056C880 `??0?$CCountedPointer@VCBase@NCameraModes@@@@QAE@PAVCBase@NCameraModes@@@Z` (was `??0CCountedPointer_0056c0f0@@QAE@PAX@Z`).

**Headers.** None changed. The home explicitly instantiates engine/CCountedPointer.h's (T*) constructor (FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY). The caller 0x0056BE00 defines the existing opt-ins FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR + FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR (the header body, visible but not expanded).

**Identical-copy edit** (coordinator 2026-12-20: no ruling needed beyond the normal gate). The caller CTCBoastUI::GlobalUpdate 0x0056BE00 carried a StandInSink stand-in body (29 bytes) for the constructor under its PDB spelling, there only for codegen. Declaring it only changes the leaf (574 -> 578 bytes); with the header's own body visible but out of line the leaf is byte- and relocation-identical and the caller's pick-any copy is comdat_cmp IDENTICAL to the home 0x0056C880 (78 bytes, the /O2 body).
**Helpers the caller now emits** (pick-any): ?DeleteData@?$CCountedPointer@VCBase@NCameraModes@@@@SIXPAX@Z (11 bytes; comdat_cmp IDENTICAL to the landed row 0x0056C0F0) and ??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z (25 bytes; no retail address, unreached).
**Proof** (respell_batch --icopy, private patch handed back): census reference target = home; the leaf leafeq-equal; decl_check.rest_equal with only the copy changed and the two new pick-any helpers allowed; gate step 6b reads the copies IDENTICAL to the homes.
**Oracle name.** 0x0056C880's auto-re-candidates name CCountedPointer_0056c0f0::CCountedPointer_0056c0f0 becomes CCountedPointer<NCameraModes::CBase>::CCountedPointer.
**Tests.** Both rows keep their HEAD tests.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x0056C880 (`CCountedPointer_0056c0f0::CCountedPointer_0056c0f0` -> `CCountedPointer<NCameraModes::CBase>::CCountedPointer`).

**Link items cleared (1).** group 2 wrong binding 0x0056C880: the home now defines the spelling its caller binds, and the caller's copy of it is identical to the home.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 0056c880 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<NCameraModes::CBase>::CCountedPointer(CBase*) becomes an explicit instantiation under its PDB spelling, and its caller's stand-in copy becomes the header body, 1 rows, 1 tracker moves (LF6 kit LF6_CPCALL_2)`
- Body: `Link-first group 2: CCountedPointer<NCameraModes::CBase>::CCountedPointer(CBase*) 0x0056C880 was a stand-in, and its caller 0x0056BE00 defined a StandInSink stand-in copy under the PDB spelling. The home is now an explicit instantiation of the shared header; the caller uses the header's body visible but out of line (leaf unchanged), so its copy is comdat_cmp IDENTICAL to the home. Built at 3007be3e42: 1 moves expected (split_fixable -> agree_pdb).`
