#ifndef FABLE_ENGINE_CATMOSCOPYINFO_H
#define FABLE_ENGINE_CATMOSCOPYINFO_H
// CAtmosCopyInfo (Ego_r.pdb, 12 bytes; element of list<CAtmosCopyInfo> CWorld::AtmosBanksWaitingToCopy). The destructor is the compiler's own
// (type records of Ego_r.pdb and FableWin.pdb).
#include "fable_string.h"
class CAtmosCopyInfo {
public:
    CWideString DVDFileName;                                 // +0x00
    CWideString HDFileName;                                  // +0x04
    long        EntryID;                                     // +0x08
};
FABLE_STATIC_ASSERT(sizeof(CAtmosCopyInfo) == 0x0c);
#endif // FABLE_ENGINE_CATMOSCOPYINFO_H
