// CTCAtmosPlayer::SetPos(const C3DVector& position) -- hands the position on to the sound emitter, if there is one
// Leaf: ?SetPos@CTCAtmosPlayer@@QAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E35F0, length 17 bytes.
// Callee: the emitter's virtual function at +0x3c (CASoundEmitter::SetPos).
// Layout: PSoundEmitter +0x0c, AtmosDefIndex +0x10 (Ego_r.pdb); the base is CTCBase (run-time type data of Fable.exe). No shared header has the class yet.
#include "engine/CTCBase.h"
#include "engine/CASoundEmitter.h"
class CTCAtmosPlayer : public CTCBase {
public:
    void SetPos(const C3DVector& position);
private:
    CASoundEmitter* PSoundEmitter;
    long            AtmosDefIndex;
};
void CTCAtmosPlayer::SetPos(const C3DVector& position)
{
    if (PSoundEmitter)
        PSoundEmitter->SetPos(position);
}
