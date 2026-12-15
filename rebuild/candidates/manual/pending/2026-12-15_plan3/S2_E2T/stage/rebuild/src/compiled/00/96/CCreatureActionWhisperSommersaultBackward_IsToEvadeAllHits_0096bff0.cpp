// Leaf: ?IsToEvadeAllHits@CCreatureAction_WhisperSommersaultBackward@@UBE_NXZ
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CCreatureAction_WhisperSommersaultBackward); the local model
//   declares it public virtual const, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
#include "rebuild_abi.h"
struct CCreatureAction_WhisperSommersaultBackward { char p[272]; unsigned char f; virtual bool IsToEvadeAllHits() const; };
bool CCreatureAction_WhisperSommersaultBackward::IsToEvadeAllHits() const { return this->f==0; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?IsToEvadeAllHits@CCreatureAction_WhisperSommersaultBackward@@UBE_NXZ); evidence: RTTI vtable slot + PDB name set.
