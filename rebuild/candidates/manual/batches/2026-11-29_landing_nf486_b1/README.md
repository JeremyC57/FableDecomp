# Landing nf486 b1 + b2 + b3 (Account A, 2026-11-29): 29 self flips onto the PDB virtual spelling (agree_pdb 31,186 -> 31,215)

Hand-back: `pending/2026-11-29_nf486_handback/` (NOTES, TRIAGE, STATUS, RULINGS_NEEDED, header_rank). Tools: `naming_batch/agent_tools/nf486/`.

## Rows
- **b1 (12), R484-1:** `virtual` added to the self in the row's own model (bcheck484 generator; `access_fix.py --virtual` skips models
  with a base clause). 0069E8F0 0069EDC0 008D6CB0 008D6D70 008D6E80 008D6F20 008D8AB0 008D8B00 008D8DD0 008D9350 008D93C0 008E0990. Every
  pool slot entry names the self's own class. **Coordinator layout check:** clang record layout HEAD v new of each self's class: 12 / 12
  identical (every model already has a vfptr; sizeof unchanged).
- **b2 (6), R484-5:** route B on the direct base `CTCDriverBase.h` under the landed FABLE_RETAIL_CTCBASE: 006E0FC0 006E13E0 00778EF0 007F1890
  0080D750 008100A0. The rows' provenance comment named "NF484 (2026-11-28)"; the coordinator corrected it to NF486 (2026-11-29) with
  same-line edits before landing.
- **b3 (11):** route B on the direct base's header, landed opt-ins: 00625950 0065B0B4 006DDA20 00771290 00787550 007875D0 00787690 00800460
  00B1A700 00BE1BA0 (R486-6: empty model + header-chain drop) 00725E60 (on CTCPhysicsStandard, the RTTI primary base of
  CTCPhysicsControlled per ghidra_out/rtti_bases.tsv: R484-5, not a re-parent).

## Gates (NF486)
Prechecks; vland HEAD v new at one path; objgate ALL_EQ under exactly the self rename, no new COMDAT, `.drectve` equal; namegate484 NO_WORSE;
pk OK; /FORCE link with planted control; strict check (r449d) no PASS -> HEADER_POLICY; the new object defines the pool's PDB virtual and not
the old self; self census NONE. No table and no header changes.

## At landing
No overlap with NF487's batch rows; no reloc_bindings line for any old / new self spelling; no `; target` marks. 29 locks released;
land_scripted.py 12 / 6 / 11 PASS. self_symbols.tsv takes the 29 new symbols. Tracker: agree_pdb 31,215, T3 19,865 (NF486's dry run).
