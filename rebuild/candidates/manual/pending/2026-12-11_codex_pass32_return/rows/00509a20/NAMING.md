# World map navigation update

The primary retains CWorldMap::GetMapNavigationAreaUpdateInfo. The FableWin debug instruction at 01C8F436 passes the map filter and a std::list<const CThingPhysical*> to the const member of CThingSearchTools. Both symbol sets give the complete signature listed in PRIMARY_OPERANDS.tsv. This replaces the CResultList and CThingSearchToolsMethods stand-ins at 00516200.

The calls at FableWin 01C8F5D4 and 01C8F6D1 identify the const CThingPhysical::GetNavCollisionLineList with a std::vector<C2DLineF>& parameter. Retail binds both calls to 006A4F60. This confirms the spelling already in NEW_NAMES.tsv for that owner. The old SCollisionLineList* spelling belongs to the earlier stand-in.

The editor calls CPhysicsMeshObject::GetAllHelperPointNames at 01C8F9D6 and passes a vector of CCharString. The corresponding retail forwarder is 00A11820. Its previously landed T::Run label described only the instructions. The PDB procedure addresses and matching types are in PRIMARY_OPERANDS.tsv.

The shared STLport __copy specialization taking C2DLineF pointers and a back_insert_iterator for std::list<C2DLineF> reproduces all 122 bytes at 00517480. The landed self label was truncated at the template argument. The full decorated name and target appear in PRIMARY_OPERANDS.tsv.

These are proposed owner-name corrections for integration. Cross-row replacement and link selection are still open. The three text operands use compiler string literals directly.
