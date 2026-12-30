// CJoystickPositionTracker::CJoystickPositionTracker() -- build the stick-position history: an empty deque of C2DVector, then resized to 30 zero positions
// Leaf: ??0CJoystickPositionTracker@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0E0A0, 80 bytes, __fastcall `ret`, returns `this`.
// Identity (label correction): the catalog's "pair<EHeroMorphType,CParticleMorphs::CEntry>" is propagated. Both callers
//   (0x00489383, 0x0048D666) are CInputProcessCombat constructors (vtable 0x012380B4) building the member at +0x28 =
//   Ego_r.pdb CInputProcessCombat::PositionTracker; FableWin.pdb ??0CJoystickPositionTracker@@QAE@XZ. Its only member is
//   RecentPositions, a deque<C2DVector> (TLC STLport: 0x28 bytes), as in the landed CJoystickPositionTracker::Push 0x00A0DFC0.
// Callees: _Deque_base<C2DVector>::_M_initialize_map @ 0x00A0E310, deque<C2DVector>::resize @ 0x00A0FC80 (landed).
// Shape: STLport 4.6 `deque() : _Deque_base(allocator_type(), 0)` -- the two default-constructed iterators and the map
//   pointer/size are zero-stored from one register, then _M_initialize_map(0) (the map pointer is STLport's
//   _STLP_alloc_proxy over the empty map allocator: a plain pointer schedules the `push 0` one store early); the body is
//   `RecentPositions.resize(30, C2DVector(0.0f, 0.0f))`, whose 8-byte temporary is stored with immediates after the pushes.
#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_DEQUE_RESIZE_DECL
#define FABLE_RETAIL_CJOYSTICKPOSITIONTRACKER_DEQUE_MEMBER
#include "engine/CJoystickPositionTracker.h"
CJoystickPositionTracker::CJoystickPositionTracker()
{
    RecentPositions.resize(30, C2DVector(0.0f, 0.0f));
}
