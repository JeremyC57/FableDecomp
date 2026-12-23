// NUISystem::CMovie::IsPlaying() -- whether the movie plays (the flag Playing, +0x15c)
// Leaf: ?IsPlaying@CMovie@NUISystem@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00548520; the last slot, 143, of CMovie's class table 0x0124881C.
// Name: Ego_r.pdb 0x005C20F0 and FableWin.pdb 0x02272590 (was CMovieRecoveredTail::IsPlaying const).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMOVIE
#define FABLE_RETAIL_CMOVIE_MEMBERS
#include "engine/CMovie.h"
namespace NUISystem {
bool CMovie::IsPlaying()
{
    return Playing;
}
}
