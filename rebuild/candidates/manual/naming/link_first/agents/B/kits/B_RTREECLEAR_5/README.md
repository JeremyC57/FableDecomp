# B_RTREECLEAR_5: The two byte-identical clear bodies over the map<CCharString, CCountedPointer<CConsoleInputBase> > tree take best-guess map::clear / _Rb_tree::clear spellings (group-1 definers reduced; pair order per R-B1-4)

B1 (account B) link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_RTREECLEAR_5.tsv`, `logs/edits.patch`). Built at 8426b2db26. Gated at 8426b2db26: `KIT_B_RTREECLEAR_5_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x009EFA10 `?clear@?$map@VCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@4@@std@@QAEXXZ` (was `?Detach_009ef6e0@CTCCarryable@@QAEXI@Z`), 0x009EFDB0 `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@3@@std@@QAEXXZ` (was `?Detach_009ef6e0@CTCCarryable@@QAEXI@Z`).

**Headers.** none

**R-B1-4 kit (one tree type), best-guess order.** Callee 0x009EF6E0's spelling is STLport's _M_erase over map<CCharString, CCountedPointer<CConsoleInputBase> > (CConsole::RegisteredConsoleInputs, Ego_r.pdb), proven in its own row and in the tree's landed destructor kit. Retail keeps two byte-identical 51-byte clear bodies over it, both unreferenced: the container's clear (STLport map.h clear() forwards to _M_t.clear(), so an out-of-line container clear COMDAT has the tree's body) and the tree's own _Rb_tree::clear. Nothing orders them (no binding, $MAP OPEN, no PDB name set holds STLport clear spellings, no constructor adjacency). Ruling R-B1-4 (main, 2026-12-20): use the one in-family data point, the bound pair 0x009AACE0 (map::clear, by 0x00D7C470's binding) below 0x009EF320 (_Rb_tree::clear): lower = map::clear, higher = _Rb_tree::clear. This is the best-guess order; both rows carry descriptive_names.tsv lines (basis style:pair-order) saying so.
**A's caveat (log 2643).** Each container-side clear spelling was checked against the three PDB name sets (grep -F on the full mangled name): none holds it (FableWin.pdb is a Dinkumware build: its clears are ?clear@?$_Tree), so both rows keep their descriptive lines. None of the three sets holds a single ??1?$_Rb_tree@ name, while FableWin.pdb has 167 ??1?$map@ names; this does not overturn the order evidence.
**Why two addresses (ICF, A log 2621; ICF_ADDENDUM.md).** Fable.exe was linked without identical-COMDAT folding (754 separate `xor al,al ; ret` bodies; a /DEBUG link, where VC7.1 link.exe defaults to /OPT:NOREF,NOICF); both bodies are byte-identical including the absolute call target and neither is referenced.
**Rows.** Both rows defined the stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z strongly over a local model (group-1 collision, 38 bodies on B_LIST). 0x009EFA10 now explicitly instantiates stlport/fable_map.h's map::clear, 0x009EFDB0 the tree's _Rb_tree::clear; both on shared headers (no row-local class model), both RELOCATION_MATCH, and the proof is leafeq with the callee pair (HAND lines: ?Detach_009ef6e0@CTCCarryable -> 0x009EF6E0's own _M_erase spelling).
**Reserved check.** reserved.py (main copy) may list these as plan5/assign/parked; parked rows are released to link_first (main 2026-12-19) and both are on B_LIST group 1.
**Home changes:** none. **Out of band:** none. **Header changes:** none.
**Ownership.** Account B link-first (B_LIST group 1), producer B1 (successor B1b).

**Link items cleared (2).** group 1 definers reduced: ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z loses 0x009EFA10 and 0x009EFDB0 (renamed / definers reduced; the stand-in keeps other definers); the stand-in binding ?Detach_009ef6e0@CTCCarryable@@QAEXI@Z loses these binders, which now bind 0x009EF6E0's own spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 009ef6e0 split_unknown -> agree_std; 009efa10 standin -> agree_descriptive; 009efdb0 standin -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The two byte-identical clear bodies over the map<CCharString, CCountedPointer<CConsoleInputBase> > tree take best-guess map::clear / _Rb_tree::clear spellings (group-1 definers reduced; pair order per R-B1-4), 2 rows, 3 tracker moves (B1 kit B_RTREECLEAR_5)`
- Body: `The two byte-identical clear bodies over the map<CCharString, CCountedPointer<CConsoleInputBase> > tree become map::clear (lower address) and _Rb_tree::clear (higher) instead of the stand-in CTCCarryable_OnKill; the order is R-B1-4's best guess from the one bound clear pair, with descriptive_names.tsv lines. Built at 8426b2db26: 3 tracker moves expected (EXPECTED_MOVES.tsv).`
