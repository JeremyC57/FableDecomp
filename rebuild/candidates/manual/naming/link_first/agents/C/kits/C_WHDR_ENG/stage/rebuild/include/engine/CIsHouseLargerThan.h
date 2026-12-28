#ifndef FABLE_ENGINE_CISHOUSELARGERTHAN_H
#define FABLE_ENGINE_CISHOUSELARGERTHAN_H
// The comparator of the house sort in CWorldMap::PopulateRegionWithVillagers (0x00502E90). Ego_r.pdb: ??RCIsHouseLargerThan@@QBE_NPBVCThingBuilding@@0@Z, empty class.
class CThingBuilding;
class CIsHouseLargerThan {
public:
    bool operator()(const CThingBuilding* a, const CThingBuilding* b) const;   // 0x00512410, out of line in Fable.exe
};
#endif
