# Ambush point Main

The FableWin and Ego_r procedures agree on the private virtual member of CHTE_AmbushPoint in register_scripts.obj. Alloc at 00D69D50 sets up the seven-slot owning table at 012D20BC. Its slot 1 at 012D20C0 is the only static reference to this leaf. The last RET is at 00D6BB7A and five INT3 bytes precede SpawnEnemies at 00D6BB80. The RTTI vtable is not emitted in this COFF. The packet has no Ego_d record for the procedure.

FableWin lists only this and TRetVoid _Fail_Val. Its disassembly gives the two termination checks in the registered wait, the parent’s two SpawnEnemies calls, Me.GetDataString at the first spawn, the crossbow string at the second, and RemoveThing(Me, false, true). The PDB SpawnEnemies string parameter is by value. The calls feed it the current position and counts 2 and 1. Neither runtime edit nor a new local is needed.

* The plain reconstruction is 174 of 187 bytes, missing the initial frame word, its zero store, returned stack adjustment and resulting loop alignment.
* Putting each live spawn under a constant true/false ternary remains 174. The callee owns the by-value string.
* Conditional first/second strings generate additional operations, giving 212/210.
* A discarded conditional Me.GetDataString temporary produces exactly 187 with all eight relocations. Its position before the wait, between the wait and spawns, or before removal is immaterial. Using the row’s literal temporary also gives the same code. The selected line uses the actual GetDataString accessor and declares no synthetic local.
* A separate optimizer-folded string comparison also yields 187. Its additional variable has no donor support and was discarded.

The retained folded expression is inferred under GOTCHAS line 230. Retail and the original compiler establish the frame operation and mechanism. Neither donor establishes the original unexecuted spelling or position. Both PDBs establish the only new function name. The actual object string and retail string agree including their NUL. Neither the new leaf nor the string has a registered caller or self requiring respell. Existing PROVEN_LANDED_WRONG families are pre-existing and the object selects their canonical spellings. There are no mapped other weak functions or emitted vtables.

The two original CodeView field lists supply the member types that the flattened layout TSV loses. FableWin 0x12377 names protected ParentClass with LF_POINTER 0x122FA, pointer mode 1 (lvalue reference), and PMasterData with 0x10092, mode 0. Ego_r 0x121BD records the same distinction at 0x12140 and 0xFED8. The final source uses the parent reference.
