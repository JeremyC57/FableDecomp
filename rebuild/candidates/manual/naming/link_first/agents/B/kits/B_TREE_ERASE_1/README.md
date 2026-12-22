# B_TREE_ERASE_1: sixteen std::_Rb_tree members take their real names, and the experience undo record's destructor becomes a pick-any copy

Account B link-first kit (B7), from sheet TREE_ERASE_1 and `naming/link_first/LINK_OWN_NAMES.tsv`. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_TREE_ERASE_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at cd0d2ece6f. Gated at 5c504d3c33.

**Problem.** Twelve `_M_erase` homes, two `clear` and two `~_Rb_tree` had stand-in names (`BuildTreeArray`, `OnKill`, `list_T_...`), some of them shared by several rows. Their callers bind the real names, so a link does not find these functions.

**Rows (22).**

| Rows | Change |
|---|---|
| 0x004508A9 0x004DA1CB 0x004DA1F8 0x004DA2D9 0x004DA333 0x004DA38D 0x004DA3BA 0x004DA40E 0x004DA495 0x004DA4C2 0x00579DCE 0x005BA7CC | `_Rb_tree<K, pair<const K, V> >::_M_erase`: explicit instantiation of stlport/fable_map.h's body, compiled for size |
| 0x004DBB91 0x00579ECC | `clear()` of the trees of 0x004DA40E and 0x00579DCE, the same way |
| 0x004DD4DB 0x00579FC1 | `~_Rb_tree()` of the same two trees, the same way |
| 0x004E2B68 | CTCHaste's deleting destructor destroys the member at +0x18 through its real tree type (it called `DestructMember_004dd4db`). Its own name stays |
| 0x005797FA | `~SExpSpendUndo` comes from the shared record of engine/CTCInventoryExperience.h (existing opt-in FABLE_RETAIL_SEXPSPENDUNDO_ONLY) instead of a strong definition over a local copy. Its name stays |
| 0x00694020 0x00694430 0x0078B640 0x008C7480 | FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY instead of the two body opt-ins. Retail calls `erase(const K&)` 0x0058119B out of line, and so does the leaf before and after; the speed-compiled copies of `_M_erase`, `clear` and both `erase` leave the object |

**Names.** One source each: the callers that bind the address by this name (`DESCRIPTIVE.tsv`, basis one-source:caller-binding, as their landed siblings 0x004DB748 .. 0x004DBCD4). No PDB name set lists STLport instances. `??1SExpSpendUndo@@QAE@XZ` is in Ego_r.pdb.
0x00579DCE also binds the pair's deleting destructor 0x005799FD by its own name instead of `Destroy_005799fd`.

**Home changes, strong -> pick-any (rule 3).** The sixteen tree members (instantiations of a shared template), and the home 0x005797FA: the three copies of it that the kit's rows emit (0x00579DCE, 0x00579ECC, 0x00579FC1) are IDENTICAL to it (comdat_cmp: bytes, relocation names, selection). Step 6b compared all 61 copies of the kit's names that landed or kit objects emit: all IDENTICAL, none differs.

**Copies.** `logs/ALLCOPIES.txt`: the kit's objects gain 9 copies of landed homes, all IDENTICAL (bytes, relocation names, selection). No PK_DEBT line.

No header edit.

**EXPECTED_MOVES (17).**
- split_unknown to agree_descriptive: 0x004508A9, 0x004DA1CB, 0x004DA1F8, 0x004DA2D9, 0x004DA333, 0x004DA38D, 0x004DA3BA, 0x004DA40E, 0x004DA495, 0x004DA4C2, 0x004DBB91, 0x004DD4DB, 0x00579DCE, 0x00579ECC, 0x00579FC1, 0x005BA7CC.
- split_fixable to agree_pdb: 0x005799FD.
Nothing gets worse.

**Tests.** The rows' landed tests, unchanged.

## Landing

- Queue subject: land: B_TREE_ERASE_1, sixteen std::_Rb_tree members take the names their callers bind, 22 rows
- Body: 22 rows, no header edit, no order with other kits.
