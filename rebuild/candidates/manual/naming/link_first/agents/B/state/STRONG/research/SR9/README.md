# SR9: persist readers, SetCameraManagerDef, GetSubDef<T> / GetDef rows

25 rows, 56 lines (55 caller lines, one home-only line). Names: 25 PROVEN (`name_proposal_check.py` OK). Routes: every line TRIED_OK, none OPEN.
`RECHECK.tsv`: 63 of 63 recipes OK (52 callers, 10 homes that need an edit, the thin row 008c7d30). No recipe binds a callee under a new wrong name (`tools/callees.py`).

## Recipes that generalise
- **GetSubDef callers.** `CDEFCLASSBASE_GETSUBDEF_BODY` + `CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY` + CDEFINITIONMANAGER, CRESOURCELIST, DEF_CLASS_BASE, CCHARSTRING, CCLASS,
  CDEFSTRINGTABLE + T's own header. Add a per-T `CDEFPOINTER_<T>_RELEASE_SIZE_BODY` when the caller emits Release of `CDefPointer<const T>`.
- **Scalar readers.** `CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES` gives inline explicit specialisations for float / unsigned long / long: a specialisation takes the
  optimize state at its definition, so a size-mode caller (pragmas AFTER the includes) still emits the speed-mode bytes of 0040efb0 / 0040f8a0 / 0040fe60.
- **Vector readers.** Size-mode GFSerialiseVectorBinaryIn needs `STLP_VECTOR_RESIZE_VALUE_DECL_ONLY` + `STLP_VECTOR_RESIZE_ONE_FORCEINLINE` (frame 0xc); speed mode uses `..RESIZE_ONE_DECL`.
- **CPersistTraits<bool>::TransferIn.** Real body, noinline, as an opt-in member; the caller keeps the traits word where retail has it.
- **Tail call through a parameter word** (00f33480): only possible when the callee body is visible; the CDefString reader body is an opt-in.
- **Transfer<unsigned long> in a speed row** (004fde80, 005079c0): naming the member emits a pick-any copy unlike its size-mode home 00431020. Expand the body through a friend opt-in instead.
- **Tree members in a map row** (007ae3d0): decl-only opt-ins for erase / insert_unique / _M_find, size bodies for `_Rb_global` increment / decrement and `less<CCharString>`.
- **CDefPointer release shape**: put the real body of the out-of-line function that takes the pointer (SetCameraManagerDef) in the unit.
- **_M_decrement copies**: `STLP_RB_GLOBAL_DECREMENT_SIZE_BODY` makes the 004294e2 copy equal (camera unit).
- A size-body opt-in with a missing prerequisite (`GETDEF_CTHINGBASEDEF_SIZE_BODY` without `CDEFPOINTER_SETDYNAMICCAST_REREAD`) hits `#error`; that trial hung until the time limit.

## Kits (rows with one kit_group land together)
- scalar_readers: 4 homes and 16 callers. booltraits: 2 callers. defstring: 00f33480 + home. deed and bribe: Option S units (the home's body in the unit; the other rows thin).
- camera: one six-function unit; proposed owner 0069ae80, the other five thin. 0069ce80 is a separate explicit instantiation.
- betting, targeting, rumble, hitoncollision, jack, scorpion, troll, summoner, balverine, whisper: GetSubDef. tattoo: 0071da70 with SR1's 0071d7c0.
- 006c9e40 (deed) emits the 0040fe60 reader copy under its right name: land scalar_readers first or together.

## Rulings or claims needed
- Homes turned pick-any: 0040efb0, 0040fe60, 00452335, 007e3820, 0069ce80 (strong today). All are explicit instantiations of templates from a shared header
  (allowed outside rule 3 as I read it). `comdat_cmp` was NOT run; run it before a kit retires copies.
- Rows outside the lanes that need a claim: 0046c3b9, 00463732, 006dba50, 004522f4, 005cc1e8, 0071d940, 007f59c0, 008026a0, 008cc8e0, 00905550, 0096a7a0, 008ccc10, 008ccbd0, 0096af60, 00430046.
  No recipe was made for them. Homes keep a wrong-named binder until those rows are edited.
- 008c6ce0, 008c74f0, 008d9e30, 008da2e0, 008d99b0 still declare a row-local derived action class (no shared header exists for those classes).

## Not checked
- Includer censuses of the new header opt-ins. All are guarded and add-only; the only changed line is SR1's `#ifdef` to `#elif` in CTCHeroMorph.h (same opt-in, same text as SR1's patch).
- Gates, kits, link. Bytes were graded only by the lane's try / recheck tools.

## Hidden binders
18 lines left. 16 already spell the proposed name: `hidden_binders.py` adds every ROUTE_ROWS caller spelling to its wrong list without comparing it with the proposal.
The two real ones are 0071d7c0 (SR1's recipe fixes it) and 008c7d30 (right once 008c74f0 is replaced; `recipes/008c7d30.cpp` shows the bytes hold with the new body).
