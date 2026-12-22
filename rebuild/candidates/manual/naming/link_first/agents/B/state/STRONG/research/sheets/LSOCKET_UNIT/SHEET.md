# LSOCKET_UNIT: LHSocket.cpp as one Option S unit (five functions are strong in two objects)
(SR17, reading only: nothing compiled. Drafts are NOT compiled. "measured" = objects that were on disk, against retail, relocations masked.)

## Names (Ego_r + FableWin, LHSocket.obj)
- 008f86a0 ResolveHost(const std::string&), 008f86f0 ResolveHost(LAddress&, unsigned long&), 008f9320 Receive (3 arguments), 008f99a0 Receive (1 argument): right at HEAD.
- 008f87a0 CreateSocket and 008f8bb0 ConvertSockaddr2LAddress are private statics (CI, not SI) in both PDBs: new selves.
- The Leaf lines of 008f86a0, 008f87a0, 008f8bb0 were cut short; the drafts have them in full.

## Rows to edit (6)
- 008f99a0: unit owner, draft. It already holds the other five bodies; three changes make them retail:
  1. CompilerFlags /O2 /Oy /W3 /GS. Without /GS the cookie of CreateSocket and Receive is missing (measured different).
  2. `__declspec(dllimport)` stands before the return type of gethostbyname and inet_ntoa. After the `*` of a pointer return type VC7.1 ignores it: direct call (5 bytes) in place of the call through the IAT (6). Measured in ResolveHost and Convert.
  3. The body of Receive (3 arguments) is the one landed in 008f9320, with its select macro and FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL.
- 008f86a0, 008f86f0, 008f87a0, 008f8bb0, 008f9320: thin rows, same flags.
- The five `__imp__` and callee bindings now stand under the thin rows' addresses; the owner's object needs the same ones (tables.tsv).

## Settled: do not decide again
- `#pragma auto_inline(off)` around the five bodies stays: 008f99a0 needs them visible and called.
- The unit replaces five strong duplicates; no pick-any form is needed.

## Other sheets
- HDR_STLSTRING_2 (kit B_SH_HDR_MISC) edits 008f99a0 for its copy of 005693b0 (113 v 151 bytes). LHSTRING and STLSTRING_HELPERS name 008f99a0 and 008f9320 as definers of 005672d0 and 00565a30. After this kit 008f9320 is a thin row, so
  those copies exist in one file only: land this first, then the string kits edit 008f99a0 alone.
- Claims: 008f99a0 is B's today; 008f86f0, 008f87a0, 008f8bb0 have released B claims; 008f9320 has none.

## Follow-ups, not in this kit
- 008f8cc0 and 008f9820 (ResolveHost), 008f8910 (CreateSocket), 008f8c00 (Convert) bind the homes under stand-in names.

## Read or inferred
- Read: sources, the two measured differences, name sets. Inferred: that 008f99a0 itself keeps its 207 bytes under /GS (it has no buffer) and with the longer Receive body.
- If 008f99a0 moves: keep its own row as at HEAD but write the five bodies `inline` + noinline (pick-any), and compare each with its home.

STATUS: READY TO TRY (compile 008f99a0 first; everything hangs on it)
