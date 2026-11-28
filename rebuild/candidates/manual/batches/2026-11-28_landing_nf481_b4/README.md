# Landing nf481 b4 (Account A, 2026-11-28): 14 T1 callers from one-argument __fastcall stand-ins onto the PDB thiscall member (16 targets proven)

Hand-back: `pending/2026-11-28_nf481_handback/` (README.md, NOTES.md, TRIAGE.tsv, STATUS.tsv, RULINGS_NEEDED.tsv). Tools are under
`naming_batch/agent_tools/nf481/`:
- `gen481.py`, a new generator on a `clang -Xclang -ast-dump=json` locator (`ast481.py`). The libclang Python bindings are not on this
  lane.
- `data_route481.py` and `scope_route481.py`, the data and made-up-scope routes, for NF480's reuse (R480-4 / R480-6).
- `master481.sh`: census, gates, finalize and table.

**Scope.** NF481's share of the 2026-11-28 T1 partition: 1,092 caller rows and 1,348 spellings, with made-up scopes and data symbols. All
1,348 lines are triaged. The main blocks: 945 port (453 special members, 317 template scopes, 97 vftables, 78 class models), 45 ruling, and
231 call-site residue. 84 more rows are built and pass the clang precheck, but are not gated; they are not landed.

## b4: 14 rows
- **Shape:** a one-argument `__fastcall` stand-in, rewritten as a call to the PDB thiscall member.
- **NF481's gates:**
  - vland HEAD = new at one path, RELOCATION_MATCH PASS;
  - objgate ALL_EQ, `.drectve` equal;
  - name_gate NO_WORSE;
  - pk 0 new NEQ;
  - /FORCE link: duplicates 0 -> 0, all 21 new names defined;
  - xrcheck OK.
- **Table:** 14 deletes and 5 adds, each proved by the compiled census (`evidence_b4/REFS.tsv`). apply_table: 0 misses.
- **At landing:** NF481's 14 locks were released; land_scripted staleness check and recheck: 14 of 14 PASS.
- **Tracker:** agree_pdb 31,031 -> 31,042, T1 1,760 -> 1,744, as NF481's sandbox dry run predicted.
- **Held** (`b4_hold/`, 10 rows):
  - 6 compile one byte shorter, because the stand-in call was a tail `jmp`;
  - 2 fail at test link and need the q2 stub rename;
  - 1 does not compile;
  - 1 has a census too big to decide.
- **R481-6 rows in b4:** 004088e0, 007fc6f0 and 007fc710 add the PDB member to the row's own existing local model.

## Recheck
`logs/recheck.log`: 14 PASS.
