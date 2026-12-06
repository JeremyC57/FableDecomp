// CThingSoundEmitter::WorldUpdate() -- slot 19: the CThing world update (0x004C8050), true only when it returned true
// Leaf: ?WorldUpdate@CThingSoundEmitter@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00836780, 14 bytes: call 0x4c8050 ; dec al ; neg al ; sbb al, al ; inc al ; ret
// Respell + port (agent BEH24, 2026-12-06, the 0x004C9030 unit: ??_7CThingSoundEmitter 0x01272C24 slot 19, emitted by the ctor row 0x008367B0):
//   the made-up self ?WorldUpdate@CThingSoundEmitter@@QAEEXZ (a non-virtual byte-returning local model) is Ego_r 0x0082A5A0 + FableWin 0x027F7BB0
//   ?WorldUpdate@CThingSoundEmitter@@UAE_NXZ (public virtual bool), declared by engine/CThingSoundEmitter.h FABLE_RETAIL_CTHINGSOUNDEMITTER_OVERRIDES;
//   the callee is ?WorldUpdate@CThing@@UAE_NXZ (Ego_r + FableWin) of FABLE_RETAIL_CTHING_ORIGINAL_VTABLE, called qualified.
// Shape: the comparison against true in an `if` keeps the byte `== 1` tail (dec/neg/sbb/inc) in al; `return CThing::WorldUpdate() == true;`
//   gives 13 bytes (DIFF at +9).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_SOUNDEMITTER
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_MEMBERS
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_OVERRIDES
#include "fable_string.h"
#include "engine/CThingSoundEmitter.h"

bool CThingSoundEmitter::WorldUpdate()
{
    if (CThing::WorldUpdate() == true)
        return true;
    return false;
}
