// CPlayerGui::SetGuildSealLevelUpPos(const C2DVector& pos) -- queue a screen position for the guild seal's level-up effect; a (near) zero position clears the queue instead
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043A4D0, length 160 bytes, `ret 4`.
// Callees: the STLport vector<C2DVector>::_M_insert_overflow @ 0x004416E0 (manifest
// "VectorReallocateDouble"); the epsilon float variable @ 0x0129BA3C (read from memory, as in 0x00499C50).
// Layout: PDrawGuildSeal (retail +0x1d0, engine/CPlayerGui.h +0x1d8 less 8); the guild seal's position vector at +0x50
// (descriptive).
// Shape: `pos.x*pos.x + pos.y*pos.y > EPS*EPS` with both components loaded first; STLport push_back (null-checked
// placement copy, else _M_insert_overflow with the _IsPODType() tag homed in the dead argument slot) and clear() as
// erase(begin(), end()) with the inlined POD copy loop of the empty tail.
extern const float DELTA_NOTIONAL_ZERO; // 0x0129BA3C

// Port (NFB13, acctB_b12b17): the queue is the shared STLport vector<C2DVector> (stlport/fable_containers.h, C2DVector under
//   FABLE_RETAIL_C2DVECTOR: a user copy constructor, so _IsPODType is __false_type), so push_back's overflow call binds the owner row's
//   protected ?_M_insert_overflow@...@IAEXPAVC2DVector@@ABV3@ABU__false_type@2@I_N@Z (0x004416E0). Was a local C2DVectorVector model
//   binding the stand-in ?_M_insert_overflow@C2DVectorVector@@... . The CPlayerGui / CDrawGuildSeal models stay row-local, as at HEAD.
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"

namespace NPlayerGui {
class CDrawGuildSeal { public:
    unsigned char   _pad00[0x50];
    std::vector<C2DVector> LevelUpPositions;                // +0x50
};
}

class CPlayerGui { public:
    unsigned char               _pad000[0x1d0];
    NPlayerGui::CDrawGuildSeal* PDrawGuildSeal;             // +0x1d0
    void SetGuildSealLevelUpPos(const C2DVector& pos);
};

void CPlayerGui::SetGuildSealLevelUpPos(const C2DVector& pos)
{
    float y = pos.Y;
    float x = pos.X;
    if (x * x + y * y > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
        PDrawGuildSeal->LevelUpPositions.push_back(pos);
    else
        PDrawGuildSeal->LevelUpPositions.clear();
}