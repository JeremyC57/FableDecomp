// CPhysicsMesh::GetNumberOfNavigationLineLevels() const -- the inline body: NavigationLines.size(). Ego_r.pdb / FableWin.pdb
// ?GetNumberOfNavigationLineLevels@CPhysicsMesh@@QBEJXZ; retail 0x00A73CF0 is its out-of-line copy.
// Users (route R-LNK2005-HEADER, pass 33 rows kit g13, 2026-12-14): the owner row 0x00A73CF0 and the Codex pass 33 row 0x00A74180
// CPhysicsMesh::CalculateLayeredNavigationLineInfo, which expands it and emits the copy (its row-local copy of this text moved here;
// declared only, that row grades DIFFER(442v472), pass 33 RECONCILE).
// Include after engine/CPhysicsMesh.h.
#ifndef FABLE_ENGINE_CPHYSICSMESHGETNUMBEROFNAVIGATIONLINELEVELS_H
#define FABLE_ENGINE_CPHYSICSMESHGETNUMBEROFNAVIGATIONLINELEVELS_H
#include "engine/CPhysicsMesh.h"

inline long CPhysicsMesh::GetNumberOfNavigationLineLevels() const { return NavigationLines.size(); }

#endif // FABLE_ENGINE_CPHYSICSMESHGETNUMBEROFNAVIGATIONLINELEVELS_H
