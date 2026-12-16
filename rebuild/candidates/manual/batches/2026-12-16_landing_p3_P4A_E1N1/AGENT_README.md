# PLAN4 kit P4A_E1N1: three mesh-manager constructors leave their destructors implicit, and their deleting destructors become thin rows

Staged and gated; nothing is landed. PLAN4 wave 2, item 8 (E1 NEQ cluster a), agent A.

- Gated on origin tip 0d33878b4d (`logs/GATED_AT.txt`, `logs/land_check.log`, run 3). The last line is `KIT_P4A_E1N1_GATES_PASS`. Run 3 re-gated the kit after a comment-only rewording: the compiler-generated evidence is now the PDB type records. Results equal run 2's.
- One kit, not parents-first: the parents' HEAD debt copies (the NEQ inline base destructors) disappear rather than change, so the edited parents carry no debt copies.
- Run 1 stopped at step 4: the three parents keep their HEAD local models, which trip the strict headers check. Run 2 passed after HDR_AS_HEAD.txt lines (1e: 0 gained warnings).

**Tracker moves: 5.** EXPECTED_MOVES.tsv equals the tracker at step 8. The numbers come from a tracker dry run (`logs/TRACKER_DRY.txt`).

| address | from | to |
|---|---|---|
| 0x00BA92B0 | rtti_identified | agree_pdb |
| 0x00BD86A0 | rtti_identified | agree_pdb |
| 0x00BD8680 | rtti_identified | agree_pdb |
| 0x00BA8C70 | split_fixable | agree_pdb |
| 0x00BD7EF0 | split_fixable | agree_pdb |

| tracker moves | count |
|---|---:|
| per kit (P4A_E1N1) | 5 |

- No address gains a spelling.
- 0x00BA8C70 goes from 2 spellings to 1 and 0x00BD7EF0 from 3 to 1: the stand-in callee spellings of the three HEAD rows leave the table.

**Result: cluster (a) is 6 E1 rows in two families. 3 built and passed, 0 failed in the gate, 3 probed and left (T3).**

| kind | rows | built / passed | left |
|---|---:|---:|---:|
| mesh managers (parents 0x00BA1AC0, 0x00BD1F30, 0x00BD1EF0) | 3 | 3 / 3 | 0 |
| particle groups (parents 0x00BB8690, 0x00BC1420, 0x00BC4CD0) | 3 | probe only | 3 (T3_ADD) |
| D4 owned addresses (folded in for screening, coordinator) | 7 | screen only | 7 (T3_ADD, D4 family line) |

Cluster (b), parent 0x006F5C10 (STLport `_Rb_global<bool>::_M_decrement`), went to agent B (`$S/p4a/for_B.tsv`).

## The finding
Retail's three deleting destructors call the direct base's destructor themselves:
- 0x00BA92B0 calls `~CEnginePrimitiveManagerStaticMeshesBase` 0x00BA8C70.
- 0x00BD86A0 and 0x00BD8680 call `~CEnginePrimitiveManagerAnimatedMeshesBase` 0x00BD7EF0.

So the derived destructors are compiler-generated, and both PDBs' type records say so: LF_ONEMETHOD attr 0x107, compgenx (Ego_r TPI 0x5A38A / 0x5A1B3 / 0x5A1AA, FableWin TPI 0x673E6 / 0x671AB / 0x6719A). FableWin also keeps public `??1` procs for them (0x02EA25A0, 0x02E841D0, 0x02E840D0), as N1_E1P0 found for its classes; Ego_r has none. At HEAD the three constructor units did the opposite:
- They declared the derived destructor out of line. Their `??_G` then called a `??1` with no home.
- They left the intermediate bases' destructors implicit. That made each unit emit NEQ inline copies of `~CEnginePrimitiveManagerOcclusionBase` (home 0x00B38590) and of the direct base's destructor (homes 0x00BA8C70 and 0x00BD7EF0). The E1 screen found these copies (`$S/names14/neq_syms.tsv`).

## Rows
**Parents, 3 owners in place.** No self or table line changes; LEAFEQ PASS (62 B, 6 relocations, no map).
- Each local model drops the derived `virtual ~<Class>();` and declares the direct base's destructor out of line, as the landed self: `??1CEnginePrimitiveManagerStaticMeshesBase@@UAE@XZ` or `??1CEnginePrimitiveManagerAnimatedMeshesBase@@UAE@XZ`.
- Each unit now emits only its constructor, its vftable and the `??_G`. The NEQ base-destructor copies are gone: 2 per parent at HEAD (pkhead), 0 now.
- Each parent's vtgate2 verdict is line-for-line HEAD's (local short table, RETAIL_LONGER).
- Their HEAD texts carry the same SHARED_HEADER_AVAILABLE warnings, so the three are in HDR_AS_HEAD.txt.

**Thin rows, 3 Option S rows of their parents.**

| E1 row | new self | parent | callee map | PDB sets |
|---|---|---|---|---|
| 0x00BA92B0 | `??_GCEnginePrimitiveManager2DStaticMeshes@@UAEPAXI@Z` | 0x00BA1AC0 | `?Dtor@CEnginePrimitiveManager2DStaticMeshes@@QAEXXZ` -> `??1CEnginePrimitiveManagerStaticMeshesBase@@UAE@XZ` | FableWin `??_G`, Ego_d `??_E` |
| 0x00BD86A0 | `??_GCEnginePrimitiveManager2DAnimatedMeshes@@UAEPAXI@Z` | 0x00BD1F30 | `?Dtor@CEnginePrimitiveManager2DAnimatedMeshes@@QAEXXZ` -> `??1CEnginePrimitiveManagerAnimatedMeshesBase@@UAE@XZ` | FableWin `??_G`, Ego_d `??_E` |
| 0x00BD8680 | `??_GCEnginePrimitiveManagerAnimatedMeshes@@UAEPAXI@Z` | 0x00BD1EF0 | `?CEnginePrimitiveManagerAnimatedMeshes_dtor@@...` -> `??1CEnginePrimitiveManagerAnimatedMeshesBase@@UAE@XZ` | Ego_d `??_G`, FableWin `??_E` |

- **Identity:** retail RTTI slot 0 of each class's vftable (0x012A5160, 0x012A7964, 0x012A7914). The body is scalar, so the kind is `??_G`.
- **Thin-row grade:** pk_all as the thin row: the leaf is EQ and no other copy is gained (`EQ 6 NOADDR 0 NEQ 0`, step 5). vtgate2: slot 0 OK, `??_G` bytes EQ (30). The table stays short as in the parent, so the verdict is VT_ACCEPT with the parent's verdict, as in the P4A_E1R2 precedent (`logs/vt_<row>.expected`).
- **Includers:** none for the 6 files. include_gate: the 3 thin-row includes are carried by their own rows.
- **Tests:** unchanged (self-contained).
- **Pending overlap:** no pending kit names any of the 6 addresses.

## Tables
- reloc_bindings: 6 lines, misses 0.
  - 3 adds: each `??_G`, witnessed by its parent.
  - 3 deletes: the stand-in callee spellings only the HEAD rows bound.
- Multi-target: 44 -> 44.
- self_symbols: 3 replaced. **Step 3c: 1,026 -> 1,026.**
- Oracle and manifest: the 3 names become `` <Class>::`scalar deleting destructor' ``.

## Gates (`logs/land_check.log`, run 3; identical to run 2)
- **1:** include_gate 0 not carried; 1e 0 gained warnings (3 notes).
- **3d:** 6 symbols lose their last address; 0 uncleared. 3b: 0 residual binders.
- **4:** 9 / 9 RELOCATION_MATCH with PASS: the 6 rows and owners plus includers; strict leaf, with strict headers for the thin rows.
- **5:** pk_all EQ 6, NOADDR 0, **NEQ 0**; debt copies changed 0. No-home copies: 0 stopping, 0 listed.
- **6:** vtgate2, 6 objects: 3 OK (the parents, HEAD verdict unchanged), 3 VT_ACCEPT (the thin rows, the parent's verdict).
- **6b:** strong-definition 0 clashes, 0 HEAD debt.
  - New-self check: 3 new selves, 12 candidate objects, 0 define a self.
  - **OUTSIDE: 0 pre-existing outside copies.**
- **7d:** LEAFEQ PASS 6 / 6.
- **7b owner link:** LNK2005 0, LNK1169 0 (HEAD also 0); gained 0.
- **8:** moves 5 == expected 5; 0 addresses gain a spelling. 8b: 2 T3 lines.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0; listed 0; 3d uncleared 0.

## T3
**Added (T3_ADD.tsv, 2 lines, source `p4a_e1n1`):**
- **The particle-group half of cluster (a):** 0x00BBA240, 0x00BC2240 and 0x00BC53E0, with parents 0x00BB8690, 0x00BC1420 and 0x00BC4CD0. One probe, no gate.
  - The out-of-line `~CEngineInternalPrimitiveParticleGroup` makes each derived `??_G` EQ and drops the NEQ `??1` copy.
  - But the units still emit `??_GCEngineInternalPrimitiveParticleGroup`. It is 30 B against its 82 B home 0x00BBA1E0, where retail's home unit inlines the destructor; HEAD's copy is 72 B, also NEQ.
  - That is a reached pick-any NEQ copy, and it cannot be booked.
- **The D4 family line (coordinator).** P4A_D4S split of the 542 addresses:
  - 7 have one RTTI owner.
  - 336 sit only in vftables with no COL, so there is no RTTI class.
  - 199 have no reference.
  - Screen of the 7 owned addresses as E1 thin rows: 4 NOLEAF; 3 with parent NEQ copies (CConsoleInputBase / CConsoleVariable `??_G`, CCountedPointer destructors).

## Landing block
Queue subject: `land: three mesh-manager deleting destructors become thin rows of their constructor units (PLAN4 kit P4A_E1N1)`

Body:
> The CEnginePrimitiveManager2DStaticMeshes, CEnginePrimitiveManager2DAnimatedMeshes and CEnginePrimitiveManagerAnimatedMeshes
> constructor units (0x00BA1AC0, 0x00BD1F30, 0x00BD1EF0) leave their destructors implicit and declare the direct base's destructor out of
> line, as retail's deleting destructors show (they call 0x00BA8C70 / 0x00BD7EF0 directly); their NEQ inline base-destructor copies are
> gone. 0x00BA92B0, 0x00BD86A0 and 0x00BD8680 take their RTTI deleting-destructor names (FableWin + Ego_d) as Option S thin rows of those
> units. Tracker: 5 moves to agree_pdb.
