# Landing nfb13_b12b17 (2026-12-08): account B's acctB_b12b17 naming lines (queue 14463-14465)

Agent NFB13 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB13.md`), coordinator account A. Agent README: AGENT_README.md.

## Rows (5 respelt / ported, 0 held)
- **0x00AC20D0:** the self is `?Sizeof@CVertexBufferBase@@QBEKXZ` (Ego_r + FableWin).
  - Retail has a byte-identical body at 0x00A18F00. It is a separate address, not a fold, and every caller of 0x00AC20D0 is vertex-buffer
    code (AGENT_README.md).
- **0x00A58720:** the self is `??RCTransformWorldCoordsToPlaneCoords@?A0xfeefc00d@@QBE?AVC2DVector@@ABVC3DVector@@@Z`.
  - FableWin only: one PDB, used as proven.
  - The Leaf line uses the prefix form (RN67-5). The tracker keeps it agree_unverified (RN67-6).
- **Binders:**
  - 0x00A90860 C3DPrimitive2::Sizeof now binds the inherited CVertexBufferBase::Sizeof (engine/CVertexBufferWin32.h, existing opt-in).
  - 0x00A5A910 and 0x0043A4D0 now bind 0x004416E0's protected `__false_type` `_M_insert_overflow` (stlport/fable_containers.h).
- No header file changes and no B row is edited.
- Strict now passes on 3 rows, where HEAD passed 0 of 5. 0x00A90860 / 0x0043A4D0 stay HEADER_POLICY, as at HEAD (R-NFB11-3).

## Landing
- reloc_bindings: 3 deletes (the stand-in Sizeof and two `__true_type` `_M_insert_overflow` lines). No adds: both right pairs were already bound.
- T3: nf308 (0x00AC20D0) is pulled (T3_PULL.tsv).
- Tracker: exactly 2 moves, 0x00AC20D0 split_fixable -> agree_pdb and 0x004416E0 split_unknown -> agree_std. Multi-target lines: 21 -> 21.
- pk: no NEQ, no gained `??_G` / `??_E` / `??1`. Witness: 0 of 5 rows miss a pair, 3 of 3 control lines.

## Flags
- F-NFB13-1: 0x00AC20C0 IsBusy has the same stand-in fault.
- F-NFB13-2: 0x00AC1F30 has a made-up self.
