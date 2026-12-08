# B12B run-4 landing, 2026-12-08 (Account B): 0x00A15890 CNavigatorManager::OutputWorld

RELOCATION_MATCH + test PASS (strict headers, no WARN / RELOC lines), 11 grades over runs 3-4. Name from Ego_r + FableWin
(`?OutputWorld@CNavigatorManager@@QAEXABVC2DVector@@E@Z`, FableWin module lib_navigator_manager.obj); the catalog label
InitializeNavigationData was wrong. Existing shared-header opt-ins only (no header change). What fixed it: the FableWin statement layout
with the PDB's local names and block scopes, the visible STLport __find / __find_if bodies (frame 0x94 -> 0x8C), and the same-source
callee GetNextNeighbour's body ahead of the function.

**R3 debt (coordinator decision, EXTRA_RULES 2026-11-27 step 3).** The in-file GetNextNeighbour body is byte-equal to retail 0x00A15140
(pick-any EQ), but it is a strong second definition of the landed row 0x00A15140: LNK2005 once object mode links both. A declaration only
leaves one store-scheduling hunk at 0x00A15B88 (DIFFER(1973v1973)), so per step 3 the choice is an Option S unit or debt. The landed
0x00A15140 row models its classes locally (no shared headers), so it cannot own a unit with this header-based row today: booked as debt,
marked `// Debt (R3 ...)` in the source. Re-port 0x00A15140 onto the shared nav headers, then fold both into one Option S unit (owner
0x00A15140, lowest address; both PDBs place them in lib_navigator_manager.obj).
One `// Inferred:` statement: the empty `if (cost != 0x40)` in the first node's default case (a debug-only error report in FableWin; retail
keeps the virtual call). The test fails without it.
