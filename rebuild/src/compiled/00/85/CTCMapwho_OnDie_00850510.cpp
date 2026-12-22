// boost::checked_delete<NCameraModes::CPhysicsForceModelBase>(NCameraModes::CPhysicsForceModelBase* x) -- the scoped_ptr<CPhysicsForceModelBase> deleter: destroy the force model and free it
// Leaf: ??$checked_delete@VCPhysicsForceModelBase@NCameraModes@@@boost@@YIXPAVCPhysicsForceModelBase@NCameraModes@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00850510, 23 bytes (+ int3 padding), `__fastcall` (x in ecx), plain `ret`.
// Name: FableWin.pdb 0x0288D150 has this spelling (debug\cm_move_on_cylinder.obj); one PDB set is enough. It null-tests, calls ~CPhysicsForceModelBase 0x00850360 and
//   frees; the owner of such pointers is boost::scoped_ptr<CPhysicsForceModelBase> (landed 0x00850530). Was the stand-in ?OnDie_Mapwho@@YIXPAVCTCMapwho@@@Z.
// Shape: Boost 1.30 boost/checked_delete.hpp `delete x` (the landed 0x00668ED0 form, /Gr: __fastcall); the destructor is declared out of line through
//   engine/NCameraModes_CPhysicsForceModelBase.h's FABLE_RETAIL_CPHYSICSFORCEMODELBASE_DTOR_DECL, then operator delete 0x00BFE9BC.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NCAMERAMODES_CBASE_POSITION
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD
#define FABLE_RETAIL_CPHYSICSCOLLISIONPOINTSOBJECT_POINTS
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_DTOR_DECL
#include "engine/NCameraModes_CPhysicsForceModelBase.h"

namespace boost {
template <class T> void __fastcall checked_delete(T* x)
{
    typedef char type_must_be_complete[sizeof(T)];
    delete x;
}
template void __fastcall checked_delete<NCameraModes::CPhysicsForceModelBase>(NCameraModes::CPhysicsForceModelBase* x);
}
