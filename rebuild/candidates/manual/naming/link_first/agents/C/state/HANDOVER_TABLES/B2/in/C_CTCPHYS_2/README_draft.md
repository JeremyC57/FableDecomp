# C_CTCPHYS_2: class tables of CTCPhysicsControlled and CTCPhysicsNavigator

Draft. Account C kit, made on C's second machine. 8 rows, 2 changed headers. No compiler flag changes. Lands after C_CTCPHYS_1 (its switches in `CTCPhysicsStandard.h` and its homes 0x00723F90, 0x00725290, 0x008E55E0).

- **Two class tables are whole and right:** 0x0126616C (99 functions, before 1) in the constructor 0x00724F50 and 0x01266314 (99, before 1) in the constructor 0x007266C0. No other row writes them (census of all rows).
- **Deleting destructors** 0x00725EF0 and 0x00727200 are thin rows of the constructors and call `~CTCPhysicsStandard` 0x00723F90 by its name; the destructors of both classes are the compiler's own.
- **Names from the tables** (Ego_r.pdb and FableWin.pdb): 0x00724FC0 `CTCPhysicsControlled::ResetMovementState`, 0x00725250 `CTCPhysicsControlled::ApplyControlledImpulse`, 0x00726750 `CTCPhysicsNavigator::SetPosition`, 0x00726780 `CTCPhysicsNavigator::ApplyControlledImpulse`. No code in Fable.exe calls the four directly; each stands in one slot of one table. Two descriptive lines go.
- **Headers:** `CTCPhysicsControlled.h` gets the switch `FABLE_RETAIL_CTCPHYSICSCONTROLLED_VTABLE`, `CTCPhysicsNavigator.h` the switch `FABLE_RETAIL_CTCPHYSICSNAVIGATOR_CTOR`; declarations only, off by default.
- **Tests:** all 8 run the row's own function; six mistakes put into the sources were all found.
