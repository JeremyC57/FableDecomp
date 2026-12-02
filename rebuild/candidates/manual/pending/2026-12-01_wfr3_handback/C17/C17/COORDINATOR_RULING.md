# Coordinator rulings (2026-12-02): C17

- **Verifier block on 0x005BC5C6 (row-local C2DVector): fixed by hand at landing.**
  - The row now includes engine/C2DVector.h in place of its local `class C2DVector { float x, y; }` and writes `out.X` / `out.Y`.
  - The verifier's probe (verify/probe/RESULT.txt) shows the object equals the porter's object (disassembly, relocations, .text md5, symbol set), RELOCATION_MATCH PASS, and the SHARED_HEADER_AVAILABLE C2DVector warning gone. The swap is source-only, so the object-level gates carry over; land_all re-grades it.
  - 0x006894C0 rides with it unchanged (same unit, one move 0x00A043A0).
  - The landed NF160 rows 0x00690480 / 0x00689C40 / 0x0068CAC0 keep the same local C2DVector: follow-up C17-C2DV.
- **C17-R1 (u24): denied. Hold 0x00BF8030 + 0x00BF84C0.**
  - A row may not gain a `??1CLandscapeBackgroundLoadTask@@QAE@XZ` Any copy beside the NoDuplicates owner 0x00BF63E0: the definer link gains a duplicate (0 -> 1).
  - Retail's `??_G` at 0x00BF8C10 expands the destructor inline, so the owner's form is the problem: re-port 0x00BF63E0 so the destructor is an inline (pick-any) definition on a class view the binders share, which also clears the duplicate HEAD rows 0x00BF8C10 and 0x00BF7F70 already make. Then u24 lands as probed (C17-F6).
