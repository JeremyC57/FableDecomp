# HP11 MsgIsHitBy unit (2026-11-29): 0x00DA7830, 0x00F09950, 0x004AAB30 (RHP10-3, RHP11-4, RHP11-5)

The pick-any self 0x004AAB30 `?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z` lands with the two rows whose in-TU copies were
NEQ. This unit supersedes HP10's UNITS/hp10_da7830, and HP7's cst_wrap_t3 texts for 0x004AAB30 / 0x00F09950. Whoever lands the rest
of cst_wrap_t3 must not overwrite 0x00F09950.

- **0x00DA7830:** HP10's MsgIsHitBy respell is kept. The local `struct CCPPointerImp` becomes `typedef CCountedPointer<CScriptThing>`
  (RHP11-5), and IsAlive takes the form the census found EQ.
- **0x00F09950:** the census's second NEQ copy, which is why it joins the unit (RHP11-4). HP7's MsgIsHitBy form plus an IsAlive
  respell.
- **0x004AAB30:** HP7's cst_wrap_t3 row, unchanged.

## HP11's gates
- vland HEAD and new PASS; leaves raw-equal.
- Census: all 257 MsgIsHitBy namers were compiled. 27 emit a copy: 25 were already EQ, and the 2 NEQ ones are this unit's rows.
- `??_7CScriptThing` tables are identical HEAD v new.
- Link of the 257 namers plus the unit: 0 duplicates; the planted strong copy adds +1.

## The coordinator's checks
- **Gained symbols:** the four CCountedPointer<CScriptThing> members 0x00DA7830 / 0x00F09950 gain are pick-any COMDATs, and no landed
  row has one as its self (self_symbols.tsv). So the extra link set RHP11-5 asks for is empty.
- **pk on the landed objects:**
  - `?IsAlive@CScriptThing@@UBE_NXZ` at 0x004AB130 is now EQ (28 B) in both objects. In 0x00DA7830 it is leaf-referenced, so R502-2
    is cleared.
  - 0x00DA7830's other NEQ copies (??_GCScriptThing, ~CSpawnedFuncBase, ~CIsThingAlive) are not leaf-referenced: RHP6-4 debt.
- **T3:** nf301 and nf326 name 0x00F09950. nf301 is a parameter-type port on its binders; nf326 is about stand-in class and parameter
  binders. The unit answers neither, so both were pulled for the run and restored, and the queue ends byte-identical.
- **Claims:** HP11's own claim line was still open and held the run. It is marked done.
- **Tracker** (against the run after the CGST landing): exactly 0x004AAB30 rtti_identified -> agree_pdb.
- **Re-witness (witness501):** 0x00F09950 RELOCATION_MATCH and 0x004AAB30 MATCH, 0 missing pairs. 0x00DA7830 fails witness501's
  clang precheck, so it is not witnessed; it compiles and grades under VC7.1.
- **Records:** HP10's two holds lines (0x00DA7830, 0x004AAB30) and the R502-2 IsAlive debt line are closed. The two rows' strict debt
  is booked (RHP6-1).
