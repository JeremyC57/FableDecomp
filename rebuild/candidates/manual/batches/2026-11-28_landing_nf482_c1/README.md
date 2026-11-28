# Landing nf482 c1 (Account A, 2026-11-28): 6 CTCInventoryBase callers onto the shared base header, selves flipped to their PDB virtual spelling

Hand-back: `pending/2026-11-28_nf482_handback/` (NOTES.md, ENTRIES.tsv, STATUS.tsv, CLASS_RANK482.tsv, RULINGS_NEEDED.tsv).
Tools: `naming_batch/agent_tools/nf482/` (classrank482, port_inv482, gate482, finalize482, sandbox482, selfcensus482, linkctl482.sh,
trackdiff482, status482; README.txt).

## Rows
0x00581A3B, 0x00581A54, 0x00581B01 (CTCInventory), 0x0056E5EC, 0x0056E60F (CTCInventoryExperience), 0x005F6B47 (CTCInventoryAbilities).
Each row drops its made-up global `CTCInventoryBase` model for `engine/NInventory_CTCInventoryBase.h` under the already-landed `_VTABLE` opt-in
(0x005F6B47 also `_ONINITIALACTIVATE`); the row's existing local model of its derived class now derives from the real base (route B, R482-1).
No header change, so no equiv_check.

## Self flip (R482-2)
Deriving from the polymorphic base makes each row's own method an override: QAE -> UAE. Evidence:
- both PDB name sets spell UAE;
- rebuild/manifest/rtti-vtables.tsv puts each row in its class's vftable at slot 40 / 41 / 61 (CTCInventory), 58 / 60
  (CTCInventoryExperience), 6 (CTCInventoryAbilities), the same slots that hold the base member it overrides (slot 58: the base's own
  0x005BC65C; slots 40 / 41 / 60 / 61: 0x005BC638 / 0x005BC649 / 0x005BC68F / 0x005BC692, inherited by CTCInventoryClothing; slot 6:
  0x005BD1EB, inherited by CTCInventoryExperience);
- NF482's census compiled 62 HEAD objects of every landed row naming the method and class: none binds or defines the old spelling;
  reloc_bindings.tsv has no line for any of the 12 self spellings (coordinator check).
`rebuild/oracles/self_symbols.tsv` takes the six new symbols (SELF_SYMBOLS.tsv), as at the nf478 / nf479 landings.

## Gates (NF482, CHECKS.tsv)
vland HEAD v new at one path RELOCATION_MATCH PASS; objgate ALL_EQ under exactly the callee + self renames, `.drectve` equal; name_gate no
worse; pick-any no NEQ; /FORCE link 0 -> 0 duplicates, 0 new unresolved, planted duplicate control fires; xrcheck resolves every callee.
First try of 0x005F6B47 bound `CTCBase::OnInitialActivate`; objgate caught it.

## At landing
NF482's 6 locks released; land_scripted.py 6 of 6 PASS, each object grading its new UAE symbol; table 6 deletes + 3 adds, 0 misses.
T3: the four nf303 lines on 0x005BC638 / 0x005BC649 / 0x005BC68F / 0x005BC692 closed (T3_CLOSED.tsv); the nf302 lines on 0x005BC65C / 0x005BD1EB
stay (they lose one binder each, T3_RESOLVES.tsv). Tracker: agree_pdb 31,044 -> 31,054, NF482's dry run.
