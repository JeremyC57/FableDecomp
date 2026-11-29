# NF507 item 3: the second tp-binder shape (F506-4), pilot of one datum end to end (batches/P3)

- Datum: 0x013CAA40 (CTBaseSingleton<CConsole>::PClass), the smallest of F506-4's datums: one free-shape binder, 0x00687F80
  CInputProcessConsole::ProcessInput, which declared a stand-in global `extern CCountedPointer_CConsole g_pConsole;` (table line
  ?g_pConsole@@3UCCountedPointer_CConsole@@A) and called the stand-in `?Reset@CCountedPointer_CConsole@@...` at 0x00413520.
- Edit (R481-1 class port, no friend needed): the stand-in struct and global are replaced by `#include "engine/CTBaseSingleton.h"`
  under `FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL` (an existing CCountedPointer.h opt-in: Reset declaration only), and the body
  reads the datum through the header's public inline `CTBaseSingleton<CConsole>::Get()` (`if (PClass.IsNull()) PClass.Reset(new T);
  return *PClass;`), which this TU expands: the private static is read by the class's own member, so the reader needs no `friend`.
  The row's self is unchanged. Its standalone test is a flat copy (RHP11-3) and stays.
- Gates: vland HEAD = new RELOCATION_MATCH PASS; leaf RAW_EQUAL under the two renames (g_pConsole -> PClass, Reset stand-in -> PDB);
  strict HEADER_POLICY both sides (debt by class: the row's local CConsole / CInputProcess models); name_gate NO_WORSE; every symbol
  gained is a PDB name (?Get@?$CTBaseSingleton@VCConsole@@@@SIAAVCConsole@@XZ both sets; ?IsNull / ??D of CCountedPointer<CConsole>
  FableWin; PClass Ego_d carved, already the table's spelling); callee differential / absolute PASS, definers PASS, control flags;
  definer link (with the PClass initializer TUs 0x012241C0 / 0x0122A900, Reset's row 0x00413520, Get's 0x00414C90 and every compiled
  row naming CTBaseSingleton<CConsole> / CCountedPointer<CConsole>) 0 -> 0 duplicates, the planted copy +1 as stated.
  - objgate NOT_EQ only by three ADDED pick-any COMDATs the inline expansion leaves: Get (pk EQ at 0x00414C90, the retail
    out-of-line copy), IsNull and operator* (NOADDR: retail has no out-of-line copy); none is referenced by the leaf (pk `n n`).
    That is the RHP1-3 / RHP3-4 / RHP7-3 form (pick-any copies, pk 0 NEQ, not leaf-reached, PDB names), not ALL_EQ.
- Table: both GONE lines are `delete`s (the table already binds the PDB spellings at 0x013CAA40, witness 0x00435530, and at
  0x00413520, witness 0x00414C90); the datum binding becomes one DATUM_WITNESSES line (raw sha1 of the new row; the row had none).
- **Rate: 1 of 1 piloted binder passes every gate run (100%).** Sub-shapes of the remaining F506-4 binders (proposed routes only: these binders were not compiled or edited here, and S2 / S3 are read from NF506 DATUMS.md and the header text, not from their bodies):
  - S1 member-of-another-class reader through Get (this pilot's form): 0x00687F80; applies wherever the binder's code is exactly the
    Get expansion.
  - S2 reader that tests or reads the datum WITHOUT the allocate step (IsAllocated-like): needs the header's existing
    FABLE_RETAIL_CTBASESINGLETON_ISALLOCATED opt-in (inline `PClass.Data != 0`) or a declaration-only Get, per binder.
  - S3 CCodeSectionManager / CDriveManager binders (0x00414CE0, 0x004B3A20, 0x00CB5B90 / 0x00406E30, 0x009A60D0): the datum is
    CTBaseSingletonNoDefaultAlloc<T>'s (engine/CTBaseSingletonNoDefaultAlloc.h); same route through that header's accessors.
  - 0x013B8790 (CPlayerGui, 19 binders) waits for the header lane (brief).
