# ATEXIT_1: the three lighting LOCAL_HEAP atexit thunks (0122AD00, 0122AD20, 0122AD40)
Nothing was compiled. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
Order: independent of ATEXIT_2 to ATEXIT_4. 6 rows edited (3 thunks, 3 initializers).
## Names
- `_$E2` for each thunk (compiler name of the static's destructor thunk, one per object; form of the landed 0122AC70 / AC90 / ACB0).
- Identity (read): Ego_r.pdb and FableWin.pdb `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__LightElementLink'` / `__ManagerLocalLight` / `__ManagerShadowedSpotLight`; retail thunks use heaps 01436ED0 / 01436FB0 / 01437450 and vftables 012A20E4 / 012A20F0 / 012A20FC, which the landed initializers bind.
## Why it did not match before
Kit P5C_EP_3 left these three open: the initializer objects gave a 10-byte `_$E2`, retail has 30 bytes. Read cause: the three initializer rows have a row-local class with a declared-only `virtual ~CDynamicObjectHeap()`, so the thunk only jumps to it. Retail's thunk is the inlined destructor: vftable store, `call Release`, `jmp ~CDynamicObjectHeapBase` = the header's body `{Release();}`.
The three sister heaps (0122AC70, AC90, ACB0; kit P5C_HEAP_2, landed) match because their initializers have that body.
## Edits
1. 012246E0, 01224730, 01224780: delete the local classes, use `engine/CDynamicObjectHeap.h` with FABLE_RETAIL_CDYNAMICOBJECTHEAP_CTOR_INLINE and FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE. The header's constructor body is the text of these rows (its comment names 012246E0 / 01224730).
2. 0122AD00, AD20, AD40: Option S thin rows that include their initializer's file.
3. NOHOME_BOOK: `??_G` of <12,16> at 00B496B0 and of <56,16> at 00B49710. <72,16> (00B496E0) is booked already.
## Decisions
- The thin rows gain `??_G` copies through vftable slot 0. Coordinator ruling 2026-12-17 (P5C_HEAP_2 README): `??_E` is a weak alias of `??_G`; book the copy at its scalar home.
- LNK2005 on the static between thunk and initializer row is the known static-pair case (EXTRA_RULES 2026-11-20, PLAN4 R1).
- Tests: 0122AD00 / AD20 / AD40 tests may call ClearCachedDefs; follow what P5C_HEAP_2 did for 0122AC70.
- Do not touch the opt-ins of the header; it has other users (add nothing).

STATUS: READY TO TRY (compile the three initializers with the header: `_$E1` equal, `_$E2` = 30 bytes; compare the `??1` / `??_G` copies with 00B495A0, 00B495F0, 00B49640, 00B496B0, 00B496E0, 00B49710)
