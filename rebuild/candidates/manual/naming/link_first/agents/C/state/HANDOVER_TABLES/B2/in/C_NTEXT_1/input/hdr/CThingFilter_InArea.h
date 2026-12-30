#ifndef FABLE_ENGINE_CTHINGFILTER_INAREA_H
#define FABLE_ENGINE_CTHINGFILTER_INAREA_H
// Base, members and access from the class records of all three PDBs. ??0CThingFilter_InArea@@QAE@ABVC2DBoxF@@@Z stands in FableWin.pdb and Ego_d.pdb:
// expanded in Fable.exe.
#include "rebuild_abi.h"
#include "engine/C2DBoxF.h"
#include "engine/CThing.h"
class CThingFilter_InArea : public std::unary_function<CThing, bool> {
public:
    CThingFilter_InArea(const C2DBoxF& area) : Area(area) { }
    bool operator()(const CThing& thing) const;                          // 0x006A7990
private:
    C2DBoxF Area;                                                        // +0x00
};
FABLE_STATIC_ASSERT(sizeof(CThingFilter_InArea) == 0x10);
#endif
