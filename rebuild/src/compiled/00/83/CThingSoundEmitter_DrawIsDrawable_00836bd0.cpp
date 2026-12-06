// CThingSoundEmitter::DrawIsDrawable() const -- slot 27: a sound emitter is never drawable
// Leaf: ?DrawIsDrawable@CThingSoundEmitter@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00836BD0, 3 bytes: xor al, al ; ret
// Respell + port (agent BEH24, 2026-12-06, the 0x004C9030 unit: ??_7CThingSoundEmitter 0x01272C24 slot 27, emitted by the ctor row 0x008367B0):
//   the made-up self ?DrawIsDrawable@CThingSoundEmitter@@QAE_NXZ (non-virtual, non-const local model) is FableWin 0x027F7860
//   ?DrawIsDrawable@CThingSoundEmitter@@UBE_NXZ (public virtual const; one PDB set: Ego_r folds it), overriding CThing slot 27
//   ?DrawIsDrawable@CThing@@UBE_NXZ; declared by engine/CThingSoundEmitter.h FABLE_RETAIL_CTHINGSOUNDEMITTER_OVERRIDES.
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

bool CThingSoundEmitter::DrawIsDrawable() const
{
    return false;
}
