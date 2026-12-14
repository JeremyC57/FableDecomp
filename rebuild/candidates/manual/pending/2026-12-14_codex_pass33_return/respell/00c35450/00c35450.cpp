// Leaf: ?Finish@CVirtualPlayer@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: CVirtualPlayer slot in the table installed by the sound event constructor.
#include "libpk/CVirtualPlayer.h"

void CVirtualPlayer::Finish() { Phase = Finished; LoopsRemaining = 0; }
