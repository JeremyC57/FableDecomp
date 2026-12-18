# CXD_C8_PKExceptions_1

Base: 48e4c0771ecf15f3ddc9fa3602aafd1fa610593f

Three decisions among eight records. One dependent unwind and four unresolved destructors remain on LEFT. The tracker reports six standin and two split_unknown records. Pending check passed against 1012 ledger lines and the kit reservation check passed. The expanded 17-address scan finds P2 and P3 owners plus parked D4. No staged files, header claims, builds or measured moves.

## C++ throw metadata

ThrowInfo 0136aa24 has destruction helper 00c10a10 and a three-entry CatchableTypeArray at 0136aa14. The first two entries have size 28h and provide the actual copy constructor addresses.

| CatchableType | Type descriptor | Retail name | Copy field | Target |
| --- | --- | --- | --- | --- |
| 0136a9f8 | 0139c940 | .?AVlength_error@std@@ | 0136aa10 | 00c13d20 |
| 0136a9dc | 0139c920 | .?AVlogic_error@std@@ | 0136a9f4 | 00c13a00 |

00c13a00 copies the imported exception base and std::string member at +ch and installs 012b263c. 00c13d20 calls it at 00c13d28 and installs 012b2644. Both tables share the std::logic_error::what body at 00c109a0. The vector length thrower 00c13840 binds both tables and throws this precise type.

## Constraints

Coordinate 00c10a10 with P2:D:001, the base destructor 00c10940 and table 012b263c with P3:L:001, and 00c13840 and 00c138f0 with P3. Verify additional throw emitters at 00c28dc0 and 00c28e50. The 012b2644 deleting slot 00c109f0 is parked D4. The base slot 00c109b0 is currently agree_pdb as CCardPositionsDef and 00c108e0 is agree_std under the same owner. Preserve both until coordinator disposition. Refresh tracker, reservations and pending decisions before any staged work.

The four nearby destructors have identical 42-byte behavior after normalizing their direct operator delete call. Each conditionally deletes +4 and clears +4, +8 and +ch. The adjacent worker vector code in DriverWorkers inlines cleanup, and the image has no direct call, direct jump or absolute pointer found to distinguish any of these four bodies. No speculative element names proposed.
