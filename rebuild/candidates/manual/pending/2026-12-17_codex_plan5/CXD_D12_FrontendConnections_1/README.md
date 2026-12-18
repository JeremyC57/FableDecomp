# CXD_D12_FrontendConnections_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

Nine PDB decisions for nine standin records. The pending check passed against 1083 ledger lines. Kit and reference reservations passed. Each assigned row has just its own spelling. No source edits, header claims, builds or measured moves.

## Matching the release functions

Ego_r public symbols give an uninterrupted sequence beginning at 0049d030 LoadProfile, followed by Update, ChooseConnection, ChooseConnectionTCPIP, CreateConnection, JoinConnection, JoinSession, CreateSession, SendString and 0049d0e0 ClearString. Each address in this interval maps to retail by subtracting 8c20h. The two ends already carry the PDB names at 00494410 and 004944c0. The known GetMaxVisibleProfileNumber at 00494520 follows AddCharToString. ClearString has a different length in Ego_r, which places those next two functions at 0049d110 and 0049d150.

FableWin independently has the exact same decorated names. Its text segment starts at 0178f000. The addresses on the decisions include that segment base. The connection block begins at 01a469e0. The load of the index, four-byte stride, +28h base and +1ech destination match ChooseConnection. The run of five bool methods has a single ret 4, third in both builds. The same ordering in two PDBs distinguishes the repeated false stubs. FableWin AddCharToString at 01a46ac0 checks for character 8 and position 127 and writes the same buffer and count offsets as retail.

## Header and tests for lane C

OWNER_UNITS assigns class:CFrontendGameComponent to C through 00494380. The nine rows are reserved for CODEX. Recheck header claims and pending reservations with C before porting the methods together onto engine/CFrontendGameComponent.h. Ego_r TPI 4f3f3 with field list 4f3f2 and FableWin 59ef4 with 59ef3 confirm private access, Connections at +28h, Sessions at +68h, String at +168h, StringPos at +1e8h and CurrentConnection at +1ech. Both PDBs give a 40h-byte array of CNetworkConnection and a pointer to that class. Keep the established retail size 1e60h. The PDBs differ later in this class.

The landed 004944c0 test demonstrates explicit instantiation for access to private methods. Reuse that approach to preserve the AAE access code, retaining the existing input probes, both calls for the empty and false-return cases and all string bounds checks. Confirm that the compiled AddCharToString argument retains the native wchar_t symbol before accepting it. Remeasure all changed includers.

## Additional address references

- 00494430  `?Update@CFrontendGameComponent@@AAEXXZ`  
  pdb. Ego_r 0049d050 and FableWin 01a43f30. Empty private method immediately after LoadProfile and before ChooseConnection in retail and Ego_r.
- 00494440  `?ChooseConnection@CFrontendGameComponent@@AAEXJ@Z`  
  pdb. Ego_r 0049d060 and FableWin 01a469e0. Both retail and FableWin calculate this +28h plus four times the long index and store the pointer at +1ech.
- 00494460  `?ChooseConnectionTCPIP@CFrontendGameComponent@@AAEXXZ`  
  pdb. Ego_r 0049d080 and FableWin 01a46a10. Empty private method immediately after ChooseConnection and before the bool methods.
- 00494470  `?CreateConnection@CFrontendGameComponent@@AAE_NXZ`  
  pdb. Ego_r 0049d090 and FableWin 01a46a20. First no-argument bool stub following ChooseConnectionTCPIP in all three builds.
- 00494480  `?JoinConnection@CFrontendGameComponent@@AAE_NXZ`  
  pdb. Ego_r 0049d0a0 and FableWin 01a46a30. Second no-argument bool stub, immediately preceding the long-argument JoinSession.
- 00494490  `?JoinSession@CFrontendGameComponent@@AAE_NJ@Z`  
  pdb. Ego_r 0049d0b0 and FableWin 01a46a40. Sole bool method in this block with a long argument. Retail returns false and pops four bytes.
- 004944a0  `?CreateSession@CFrontendGameComponent@@AAE_NXZ`  
  pdb. Ego_r 0049d0c0 and FableWin 01a46a60. First no-argument bool stub immediately after JoinSession.
- 004944b0  `?SendString@CFrontendGameComponent@@AAE_NXZ`  
  pdb. Ego_r 0049d0d0 and FableWin 01a46a70. Final no-argument bool stub immediately before the existing ClearString in all builds.
- 004944e0  `?AddCharToString@CFrontendGameComponent@@AAEX_W@Z`  
  pdb. Ego_r 0049d110 and FableWin 01a46ac0. The private wchar_t method after ClearString edits String at +168h and StringPos at +1e8h with the same 127 limit and backspace branch.
