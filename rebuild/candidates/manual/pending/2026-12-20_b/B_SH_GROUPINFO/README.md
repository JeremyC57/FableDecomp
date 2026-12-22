# B_SH_GROUPINFO: callers lose their stand-in callees and second copies, and a tree iterator and a tree insert take their real names

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_SH_GROUPINFO.tsv`, `logs/edits.patch`).
Built at 77258ba318. Gated at a7897239b4.

**Problem.** The rows name their callees by stand-ins on row-local models, or hold a second definition of a landed function, so a link does not reach the home or meets the function twice.

**Rows (15, nine small groups; each group stands alone).** No header edit.

| Group | Rows | Change |
|---|---|---|
| Vertex block tree, map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo> | 0x00ADAC30 0x00ADBA40 | real STLport tree; iterator `operator++` (was CRetailTreeIterator::Increment) and `insert_unique(hint, value)` (was in a RecutTree_ namespace) |
| Camera focal position | 0x00853BA0 | shared headers; own name UAE, it is virtual |
| Smoke generator | 0x00722590 0x00722740 | GetSubDef<CSmokeGeneratorDef> 0x00722D30 and push_back 0x00723270 from the shared headers |
| Carrying | 0x006A2540 | GetSubDef<CCarryingDef> 0x006A2FA0 and the slot vector's growth function 0x006A3A70 |
| Navigation def | 0x009195D0 0x0092C070 | GetSubDef<CCreatureNavigationDef> 0x006CD2F0 |
| Particle emitter unit | 0x00AEB060 0x00AEB600 0x00AEB6D0 0x00AEB790 | one unit, owner 0x00AEB060; two rows called the list and the pointer by stand-ins, 0x00AEB790 held a strong copy of Insert |
| Trap update time | 0x007888B4 | 0x00787C62 as the file-local function it is |
| Explosion effect | 0x0080D0B0 | 0x0080C190 the same way; the invented member CExplosionDef::GetEmitterSpacing goes |
| Staff effect | 0x008C9C80 | 0x008C9A40 the same way |

**Names.** All class members and free functions above are in Ego_r.pdb, FableWin.pdb or both. The tree functions are STLport spellings over the PDB class CVertexGroupBlockOptimiser::CGroupInfo, as landed 0x00AD94F0 and 0x00ADB740 spell them.

**Home changes, strong -> pick-any (1).** Each copy the kit's rows emit is IDENTICAL to its home (`logs/ALLCOPIES.txt`).
- 0x00ADAC30: template member, emitted by 0x00AD94F0 as well.

**Copies.** `logs/ALLCOPIES.txt`: the rows' objects emit 71 copies of functions that have a landed home; all 71 are IDENTICAL to the home as it stands with this kit (bytes, relocation names, selection).

**What stays open.**
- 0x006A2540 calls 0x006A3F20 as `std::sort<...>` (the binding line exists, witness 0x00814260); the self of 0x006A3F20 still has the old name, as at HEAD.
- 0x006CD890 and 0x006CD7B0 were planned and came out: 0x006CD890 is the constructor with a reference in both PDBs, and its one landed caller 0x006CC6B0, a row another lane holds, still binds the pointer form.
  They follow when that row is free; until then 0x006CD890 binds 0x006CD2F0 by its stand-in, so that function has no move here.
- The deleting-destructor thunks 0x00A55400, 0x00B38CC0 and 0x00B86510 came out: their owner units hold vftables of classes with several bases, which need a slot proof of their own. They follow as a separate kit.
- 0x00889CB0, `reserve` of the environment theme vector, came out: 0x008884D0 and 0x008886E0 use their own, different copies of `reserve` and `__destroy_aux`, which have to change in the same kit.
- 0x005B406D was planned and came out: its real name collides with a strong stand-in body of the same function in 0x005B413D, which another lane holds. The two have to land together.
- 0x00787C62, 0x0080C190 and 0x008C9A40 are file-local in retail; their callers could join them in one unit later.

**EXPECTED_MOVES (14).**
- split_fixable to agree_pdb: 0x004C12D0, 0x006A2FA0, 0x00722D30, 0x00787C62, 0x0080C190, 0x008C9A40, 0x00AE9450, 0x00AEB060.
- split_unknown to agree_std: 0x006A3A70, 0x00723270, 0x00ADAC30, 0x00ADAE60, 0x00ADB740.
- agree_unverified to agree_pdb: 0x00853BA0.
Nothing gets worse.

**Rows without a respelt symbol (3).** 0x00722740, 0x00AEB060 and 0x00AEB790 change text, selection or copies only; their names stay (`logs/HAND.tsv`; the unchanged names are dropped from RENAMED.tsv, they are not retired).

**File-local callees.** 0x00787C62, 0x0080C190 and 0x008C9A40 are already bound under these names by other landed callers, so the kit deletes the stand-in lines and adds none.

**Tests.** The rows' landed tests, unchanged.

## Landing

- Queue subject: land: B_SH_GROUPINFO, nine small caller groups reach their homes, and a tree iterator and a tree insert take their real names
- Body: 15 rows. Callers use the shared headers instead of stand-in callees and second copies; the particle emitter rows become one unit of 0x00AEB060; 0x00ADAC30 turns pick-any. No header edit.
