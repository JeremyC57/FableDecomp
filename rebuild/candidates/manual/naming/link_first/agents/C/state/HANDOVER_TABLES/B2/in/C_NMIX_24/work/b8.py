from b3 import *
t=rd('0090c2d0')
for a,b in (('const CThingPlayerCreature* player','CThingPlayerCreature* player'),('const CTCVolumeContainmentTracker* inside','CTCVolumeContainmentTracker* inside'),('player->PeekTC(TCI_VOLUME_CONTAINMENT_TRACKER, &inside)','player->GetTC(&inside)'),('const CThingBuilding* building = static_cast<const CThingBuilding*>','CThingBuilding* building = static_cast<CThingBuilding*>'),('const CTCTrespassable* tres','CTCTrespassable* tres'),('building->PeekTC(TCI_TRESPASSABLE, &trespassable)','building->GetTC(TCI_TRESPASSABLE, &trespassable)'),('const CTCBuyableHouse* house','CTCBuyableHouse* house'),('building->PeekTC(TCI_BUYABLE_HOUSE, &house)','building->GetTC(&house)')):
    assert t.count(a)==1,a; t=t.replace(a,b)
wr('0090c2d0',t)
