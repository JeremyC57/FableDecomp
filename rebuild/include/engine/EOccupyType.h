#ifndef FABLE_ENGINE_EOCCUPYTYPE_H
#define FABLE_ENGINE_EOCCUPYTYPE_H
// EOccupyType (new, agent BEH27, 2026-12-06, rows 0x0087C420 CTCSinglePersonOccupiable::IsOfType / 0x00703780 CThingObject::IsCover):
// Ego_r.pdb LF_ENUM 0x2795B `EOccupyType` (unique name W4EOccupyType@@, underlying int), field list 0x2795A. The argument type of
// ?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z (Ego_r + FableWin); flag values tested against COccupiableDef::TypeFlags.
enum EOccupyType {
    OCCUPY_TYPE_NONE = 0,
    OCCUPY_TYPE_COVER = 1,
    OCCUPY_TYPE_SLEEP_POINT = 2,
    OCCUPY_TYPE_PREFERRED_FIRE_POINT = 4
};
#endif // FABLE_ENGINE_EOCCUPYTYPE_H
