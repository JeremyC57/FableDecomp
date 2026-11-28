# Landing nf480 b1 (Account A, 2026-11-28): 13 T1 callers respelled onto the proven PDB signature (5 targets proven)

Hand-back: `pending/2026-11-28_nf480_handback/` (NOTES.md, TRIAGE.tsv, STATUS.tsv, RULINGS_NEEDED.tsv). Tools are under
`naming_batch/agent_tools/nf480/` (`rebind480.py`, built on NF443's rebind443.py, plus census and finalize helpers; README.txt).

**Scope.** NF480's share of the 2026-11-28 T1 partition: 382 caller rows and 566 spellings, where the caller has the right name and scope
but stand-in parameter or return types. The script triage covers all 566 lines. Only b1 is clean; the rest needs a ruling, a port or a
route not yet run (STATUS.tsv, and one T3 family line `nf480`).

## b1: 13 rows, callee-only respells, no header change
- **Rows:** 00502170 006e1080 00810fe0 00811040 0083c690 00857b70 008c0900 00941550 00b3b6d0 006aeea0 006eb390 008c8180 008cb780.
- **NF480's gates (`CHECKS.tsv`):**
  - vland HEAD and new at one path, RELOCATION_MATCH PASS;
  - objgate ALL_EQ, `.drectve` equal;
  - name_gate NO_WORSE;
  - pk: no new NEQ, and identical pk_all lines;
  - xrcheck OK;
  - /FORCE link: duplicates stay 0, and the planted control fires.
- **Table** (ref_scan census): 7 deletes and 1 add in TABLE_CHANGES; 1 rewitness in HAND_TABLE_CHANGES (`GetPlayerManager` onto
  0x0083C800). apply_table: 0 misses.
  - 5 lines (GetPItem / SetPItem / GetDefinitionManager spellings, too common to scan) keep a witness that is now stale (R480-7, open).
- **Tracker:** 0x004FAFF0, 0x00692910, 0x006D4E60, 0x00733CF0 and 0x00A5D7C0 go split_fixable -> agree_pdb. agree_pdb 31,026 -> 31,031,
  exactly NF480's sandbox dry run.
- **Held** (`b1_hold/`):
  - 0x00449CB0: the row models CPlayer as `struct`, so it binds `AAU` (R480-5).
  - 0x00962A90: its target is the T3 nf293 unit.

## At landing
- NF480's 13 locks were released, then land_scripted.py ran: staleness check, recheck 13 of 13 PASS, table 7 deletes + 1 add.
- **Agent slip:** NF480 briefly locked 4,686 candidate rows during its census prep, then released them all through lock.sh. No landing
  held on them.

## Recheck
`logs/recheck.log`: 13 PASS.
