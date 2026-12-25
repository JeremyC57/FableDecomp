# C_CTCPHYS_1: class tables of the physics components CTCPhysicsBase, CTCPhysicsStandard and CTCPhysicsLight

Account C kit, made on C's second machine. 19 rows, 3 headers (2 of `engine/` changed, 1 new). No compiler flag changes.

- **Three class tables are whole and right now:** 0x0125D2C4 (97 functions, before 28), 0x01265F84 (99, before 1) and 0x01265DFC (97, before 1), in every row that writes them.
- **The home 0x006B14F0 goes from strong to pick-any** (`HOME_CHANGE.tsv`): it is `~CTCPhysicsBase`, which both PDBs mark as compiler-generated.
- **Names from the tables and their callees:** 0x006AF790 `ResetInterpolation`, 0x006AFBF0 `DrawGetPhysicsDebugInfo`, 0x006B0150 `OnDroppedFromUpdateList`, 0x006B1450 `GetRHSet(float)`, 0x00880800 `HasCollidedWithThingAt`, 0x008803E0 `HasSphereSphereCollidedAt`, 0x00880510 `HasSphereSphereCollidedFromTo`, 0x00723A60 `IsOnAnyStationarySurface`, 0x008E55E0 `UpdateOnSurface`, 0x008E5480 `GetOnSurfaceParameters`, and the deleting destructors 0x006B14D0 and 0x00723450.
- **Units:** 0x006B14D0 and 0x006B14F0 are thin rows of the constructor 0x006B0730, 0x00723450 of the constructor 0x00723400, 0x00723F90 and 0x00724DE0 of the file of 0x00723FD0, which holds constructor and destructor.
- **Tests:** 14 tests run the row's own function; ten mistakes put into the sources were all found. The other five rows (0x008803E0, 0x00880510, 0x00880730, 0x008E5480, 0x008E55E0) change names only and keep a test that is a model.
- **Open:** 0x006AF6D0 `CTCPhysicsBase::SetThingStandingOn` has landed under a made-up class; its callers 0x00723630, 0x00725290 and 0x008E55E0 bind another spelling than both PDBs have.

## Landing
- Queue subject: `land: class tables of the physics components (C_CTCPHYS_1)`
