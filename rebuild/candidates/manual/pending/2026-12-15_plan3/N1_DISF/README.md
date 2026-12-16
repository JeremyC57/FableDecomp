# Plan 3 kit N1_DISF: three lib_data_stream rows stop emitting the old-spelling `??0CDataStream@@QAE@XZ` copy (the N1_DIS follow-on)

Staged and gated; nothing is landed. PLAN3 N1 round 7. This is the letters-only follow-on that the advisor's N1_DIS ruling asks for
(EXTRA_RULES 2026-12-16, item 5), gated on the origin tip with N1_DIS landed (`logs/GATED_AT.txt`).

## What changes
- **N1_DIS gives 0x00993AF0 its PDB self** `??0CDataStream@@IAE@XZ` (Ego_r / FableWin lib_data_stream.obj proc 1: protected,
  user-declared, out of line).
- **The left-over copies.** Four landed rows still define an inline public `CDataStream()` in their local models. They emit the old spelling
  `??0CDataStream@@QAE@XZ` as an unreferenced 18-byte pick-any copy, booked by N1_DIS as `emitter:00996be0`.
- **This kit fixes three of them**, declaration only, as the ruling says:
  - 0x00996F00 `??_GCDataOutputStream@@UAEPAXI@Z`;
  - 0x00996F30 `??_GCFileDataOutputStream@@UAEPAXI@Z`;
  - 0x009971A0 `??_GCFileDataInputStream@@UAEPAXI@Z`.

  In each row the inline `CDataStream() { }` of the existing local model becomes `protected: CDataStream();`. That is the PDB access and
  the unit's strong home, referenced instead of carrying a body. No model is added and no layout changes.
- **No graded leaf changes.** Each row's leaf is its deleting destructor, which never calls the constructor. Only the row's construction
  scaffolding (`MakeStream_00996f00` / `Create_CFileDataOutputStream` / `Create_CFileDataInputStream`, which emit the vtable) now calls
  `??0CDataStream@@IAE@XZ` instead of inlining it.
- **Pilot first, as asked:** 0x00996F00 alone (the advisor's choice; 0x00996BE0 is the booking's emitter). Its HEAD object defined the 18 B
  copy, its new object defines none, and its leaf is LEAFEQ PASS. The other two followed the same way.
- **The rows are all three in lib_data_stream.obj in both PDBs:**

  | row | Ego_r | FableWin |
  |---|---|---|
  | 0x00996F00 | Release proc 115 `??_GCDataOutputStream` | Debug proc 35 |
  | 0x00996F30 | proc 116 `??_ECFileDataOutputStream` | proc 77, also `??_E`; landed `??_G` leaf per GOTCHAS NF424, unchanged |
  | 0x009971A0 | proc 117 `??_GCFileDataInputStream` | proc 70 |

- **Leaf lines.** The `// Leaf:` lines of 0x00996F30 and 0x009971A0 were bare prefixes (`??_GCFileDataOutputStream`). The strict-leaf
  regrade read them as LEAF_MISMATCH, so they are now the full mangled leaves.
- **Labels.** Their catalog labels move from `` `scalar_deleting_destructor' `` to `` `scalar deleting destructor' `` (MANIFEST_RELABEL.tsv,
  GOTCHAS NF424). The tracker does not move.

## 0x00996BE0 is not in this kit (T3_ADD line)
- **Why not.** 0x00996BE0 `?ReadString@CDataInputStream@@QAE?AVCCharString@@K@Z` (Ego_r proc 111, FableWin proc 18) builds a
  CMemoryDataOutputStream local. Its graded leaf inlines CDataStream(): the direct call to CBaseClassNonCopyable() 0x0099A2F0, as retail
  does, because proc 1 is defined earlier in the same TU. An out-of-line declaration would make the leaf call `??0CDataStream@@IAE@XZ`, so
  the declaration-only fix does not apply.
- **The route.** The row becomes a thin row of the 0x00993B50 unit (T3_ADD line).
- **The booking stays.** `??0CDataStream@@QAE@XZ emitter:00996be0` remains valid and needed, because its emitter still emits the copy. It is
  struck when 0x00996BE0 joins the unit.
- **Step 3n cannot delete a booking.** It only appends lines and checks that an existing symbol keeps its shape (land_check.sh step 3n), so
  that strike goes to the coordinator.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 3 staged sources, 0 gained warnings; 3 notes, one each: "1 declarations added to the local model of CDataStream, which has a shared header" (the declaration-only fix on the existing model) |
| tables | none; 3c 1,027 -> 1,027 |
| 3d orphans | 0 symbols lose their last address |
| 4 regrade | 3 / 3 MATCH or RELOCATION_MATCH with PASS (strict leaf; HDR_AS_HEAD.txt: all 3 keep the local models they carry at HEAD, the N1_IDA precedent) |
| 5 pk_all | EQ 6, NOADDR 6, NEQ 0; debt copies changed 0; no-home: 0 stopping, 3 listed |
| 6 vtgate2 | 3 objects, 3 OK |
| 6b | 0 clashes; 4 HEAD debt (below); selection change 0; new selves 0 |
| 7d LEAFEQ | 3 / 3 PASS (46 / 52 / 49 bytes, leaves unchanged) |
| 7b owner link | LNK2005 gained 0 (HEAD side 0 lines, kit side 0 lines; 0 definers) |
| 8 tracker | 0 moves == EXPECTED_MOVES (empty) |
| last line | `KIT_N1_DISF_GATES_PASS` |

- **N1_TOOLS3 lines.**
  - Debt copies changed: 0.
  - No-home: 0 booked, 0 stopping. 3 are listed (unbooked, unreached): each row's own default ctor of the derived class
    (`??0CDataOutputStream@@QAE@XZ`, `??0CFileDataOutputStream@@QAE@XZ`, `??0CFileDataInputStream@@QAE@XZ`). Step 5 reads them as changed,
    because they now call `??0CDataStream@@IAE@XZ` where HEAD's inlined it.
  - Orphan census: 0 symbols.
- **6b HEAD debt (unchanged pairs that predate the kit).**
  - 0x00996F00's pick-any `??0CDataOutputStream@@QAE@XZ` against the strong home 0x00993E00.
  - The pick-any `??1CDataStream@@UAE@XZ` copies of all three against the strong 0x00993B10.
  - The first copy's callee changes, as above. Its pairing with the strong home, a loud LNK2005 in a full link, does not.
- **The full link.** The three rows' `??0CDataStream@@QAE@XZ` copies leave. After this kit only 0x00996BE0 emits that symbol.
- **Multi-target, tracker moves, table changes:** none.
- **Rows at or above 0x00840000:** all three. They are lib_data_stream rows assigned to N1, and no `pending/*/S2_*` kit names them. No
  other pending kit lists them in FILES.tsv or KIT.tsv.

## T3 lines
- **Added (T3_ADD.tsv, 1 line):** 0x00996BE0 unit membership, above.
- **To reword (coordinator):** N1_DIS's 0x00993AF0 no-home line lists 4 emitters; after this kit there is 1 (0x00996BE0).
