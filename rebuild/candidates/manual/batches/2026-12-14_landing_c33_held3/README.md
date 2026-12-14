# Landing c33_held3 (2026-12-14): three Option S units from the Codex pass 33 return (rows the owner held for review)

Codex held five rows of pass 33 for Claude as four proposed Option S units. Agent review (`pending/2026-12-14_codex_pass33_return/held5/`,
README + evidence) staged and gated them; the coordinator (account A) landed the three that meet the repo's Option S rule (GOTCHAS
2026-11-24, nf376 / nf379: one retail .obj = one TU, two sources). The fourth, eventunit63 (CSoundEvent, 0x00C20720 / 0x00C213C0), stays
parked: no object or name record exists for it anywhere, and it needs an owner ruling (held5/README.md "eventunit63").

| Unit | Owner (new row) | Thin rows | Companions | Membership (FableWin.pdb + Ego_r.pdb) |
|---|---|---|---|---|
| headunit63 | 0x00752B00 `CTCLook::SetHeadLooking` (757 B) | 0x00751FC0 IsWithinYZHeadRange (respelt `AAE_NM`) | | tc_look.obj |
| deedunit63 | 0x007BB1F0 `CTCTrespasser::FrameUpdate` (960 B) | 0x007BADD0 GetDeedType | 0x007BB660 GetAllThings respell (required: the owner emits that instance), 0x00700780 AttachOpinionSource self respell | tc_trespasser.obj |
| allocatorunit63 | 0x00A64EF0 `CMemoryAllocatorVariableSize::RemoveFromTree` (305 B) | 0x00A64680 RotateLeft (new row, MATCH), 0x00A646E0 RotateRight, 0x00A64740, 0x00A64910, 0x00A64E70 | | lib_memory_allocator_variable_size.obj |

**Name correction (agent, three sources):** retail 0x00A64680 is `RotateLeft` and 0x00A646E0 is `RotateRight` (Codex and HEAD had them
crossed): Ego_r bodies instruction-identical, the first field read (`node+4` = PRightChild in RotateLeft) and Ego_r object order. 0x00A646E0's
files, catalog entry, manifest, oracle name, label and binding move from RotateLeft to RotateRight; bytes unchanged.

## Steps
1. Manifest: new line 0x00A64680 RotateLeft (appended, as earlier new starts); 0x00A646E0 renamed RotateRight. boundary-starts.tsv: 0x00A64680.
2. `vland.py --land` (strict headers + strict leaf) for the three owners (`logs/owners_vland.log`), then 0x00A64680 (`logs/thin_vland.log`):
   catalog entries, oracle lines and the lander's bindings. The four new rows' files then replaced with the staged copies (the lander drops
   the final newline; text otherwise identical).
3. The thin rows and companions copied from the agent's staged set; all 25 files equal the SHA-1s in `held5/units/*/FILES.tsv`.
   `CMemoryAllocatorVariableSize_RotateLeft_00a646e0{,_test}.cpp` removed (renamed to RotateRight); no other file referenced them.
4. Tables: `TABLE_CHANGES.tsv` through apply_table (2 deletes, 2 adds; misses 0; multi-target 20 -> 20); 12 self_symbols lines
   (`self_add.tsv`); `relabel.tsv` (0x00A646E0) through relabel_tab.py; `ghidra_out/labels_c33_held5_2026-12-14.tsv` (4 labels).
   The header line the allocator needs (`IsNodeBlack`) landed with the header batch `2026-12-14_landing_c33_headers`.
5. Bookkeeping: c32book `book` dropped the three owners from UNMATCHED_ROWS / UNMATCHED_NOW and marked pass 32 RESERVED.tsv landed.

## Coordinator's checks
- Regrade on the landed tree (`logs/rgm_vland.log`, strict headers + strict leaf, with includers: none beyond the 12): 12 of 12
  MATCH / RELOCATION_MATCH with test PASS (MATCH: 0x007BADD0, 0x00A64680, 0x00A646E0, 0x00A64740).
- Landed callers (`logs/rgc_vland.log`): 8 of 8 RELOCATION_MATCH PASS, warnings as at HEAD (0x00784260's RELOC_CONFLICT on RemoveDeed and
  its RELOC_NAME on 0x00700780 are HEAD's own; the latter goes with the naming pass, held5/NAME_FIXES.tsv).
- pk_all --leaf on the 12 objects (`pk/`): 81 EQ, 153 NOADDR, 0 NEQ; every `# leaf` line names the row's self.
- s_unit_check --objdir (`logs/s_unit.log`): the three units OK, DEF checked; the 3 FAIL and 2 UNCHK lines are HEAD's own.
- Tracker (naming_status --dump-rec, before v after): exactly the 9 moves of `EXPECTED_MOVES.tsv` (all to agree_pdb), none unexpected.
- Real VC7.1 link (c32x/work/lnk.py) of one object per unit + the two companions + the 8 callers: rc 0, no LNK2005 / LNK1169.
