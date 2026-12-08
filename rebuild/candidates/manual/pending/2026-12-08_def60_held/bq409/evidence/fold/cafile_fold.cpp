// DEF60 bq409 (b): the compiler-generated ~CAFile (Ego_r + FableWin type records: `public virtual compiler-generated`) emitted out of
// line in a TU where ~CBaseClass / ~CBaseClassNonCopyable are defined (as the landed 0x0099A300 TU), to compare with retail 0x0099A300.
// Leaf: ??1CAFile@@UAE@XZ
#include "fable_string.h"
#include "engine/CAFile.h"
CBaseClass::~CBaseClass()
{
}
CBaseClassNonCopyable::~CBaseClassNonCopyable()
{
}
void ForceCAFileDtor(CAFile* p) { p->CAFile::~CAFile(); }
