# B_PROTACCESS_2: two CWideString callers move onto fable_string.h and bind AllocStringData by retail's protected spelling (IAE)

**Replaces B_PROTACCESS_1** (not committed). That kit patched the binders' row-local CWideString models, although fable_string.h
already models the class with AllocStringData protected. In this kit the binders use the shared header, and no row-local class model
is left in them.

Account B link-first kit (B2, group 2: wrong binding). Built with `respell_batch.py prep / build --headers` (hand row edits;
`logs/B_PROTACCESS_2.tsv`, `logs/edits.patch`). Built at c272fe5245. Gated at 5664fe7a66: `KIT_B_PROTACCESS_2_GATES_PASS` (`logs/land_check.log`).

**Problem.** CWideString::AllocStringData is protected in both PDBs (Ego_r.pdb + FableWin.pdb:
`?AllocStringData@CWideString@@IAEPAVCWideStringData@@PBGJ@Z`, the self of 0x0099B3C0; fable_string.h declares it so under
FABLE_RETAIL_CWIDESTRING). Two callers had local models that spelt it private (`AAE`) or public (`QAE`).

**Rows (2, in band, not on B_LIST: binders of the B_LIST address 0x0099B3C0).** Both grade RELOCATION_MATCH, with pk_all NEQ 0.
- 0x0099B940 CWideString::operator+=(const wchar_t*), was `AAE`.
  - The local CWideStringData / CWideString models are gone. The row uses fable_string.h (FABLE_RETAIL_CWIDESTRING +
    FABLE_RETAIL_CWIDESTRING_MAKEOWNCOPYOFDATA: the protected `?MakeOwnCopyOfData@CWideString@@IAEXXZ`).
  - The append callee 0x0099C7E0 stays the landed opaque extern "C" helper. It is a function, not a class model.
- 0x0099B770 CWideString::SetAsSubString, was `QAE`.
  - The local CBasicStringW / CWideStringData / CWideString models are gone. The row uses fable_string.h (FABLE_RETAIL_CWIDESTRING;
    FABLE_RETAIL_CWIDESTRING_SPRINTFDYNAMIC for the local-copy UnassignString shape the row comment describes;
    FABLE_RETAIL_SUBTITLE_WRAP_BODY_PASS29 for the SetAsSubString declaration).
  - The inline ~basic_string / ??_GCWideStringData / UnassignString copies it now emits are pick-any, with no pk_all NEQ.

**Kept out.**
- 0x0099B9A0 operator+=(wchar_t) cannot be built on the header yet. Its body appends through CWideStringData::Append (Data is protected
  in the header). The header's inline Append (FABLE_RETAIL_CWIDESTRINGDATA_APPEND_CHAR + FABLE_RETAIL_CWIDESTRING_FILL_PASS32) does not
  compile: stlport/fable_string.h line 372, `'assign' : is not a member of 'std::char_traits<C>'` for unsigned short. The declaration-only
  Append would add a call that retail does not make. It keeps its `QAE` binding for now.
- 0x0099BE70 was not tried in this kit. Its same-TU noinline AllocStringData stand-in body needs a header body for AllocStringData,
  which fable_string.h only declares. Left as a follow-up.

**Table.** The `AAE` line is deleted, because its only binder is respelt. The `QAE` line stays (rewitness): 0x0099B9A0 and 0x0099BE70
still bind it. 0x0099B3C0 stays split.

**Not in this kit.** The three vector::_M_insert_overflow selves stay dropped, as in B_PROTACCESS_1 (step-6b pick-any copies DIFFERENT).

**Headers.** None changed. **Moves.** None. **Left.** 0 lines.

**Ownership.** Account B link-first (B_LIST group 2, address 0x0099B3C0), producer B2 (successor B2b).

## Landing
- Queue subject: `land: two CWideString callers move onto fable_string.h and bind AllocStringData by retail's protected spelling, 2 rows (B2 kit B_PROTACCESS_2, replaces B_PROTACCESS_1)`
- Body: `Link-first group 2 (account B, B2): operator+=(const wchar_t*) and SetAsSubString drop their row-local CWideString models for fable_string.h, whose AllocStringData is protected as in the PDB; the private spelling's table line goes. Built at c272fe5245.`
