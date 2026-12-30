from b3 import *
R('0090c2d0',('''            if (building->GetType() == CThingBuilding::StatGetType() && GetCreature().GetTC(&member) && member->GetPVillage()) {
                return true;
''','''            if (building->GetType() == CThingBuilding::StatGetType() && GetCreature().GetTC(&member) && member->GetPVillage()) {
                const CTCVillage* village = member->GetPVillage();
                const CTCTrespassable* trespassable;
                if (building->PeekTC(TCI_TRESPASSABLE, &trespassable) && trespassable->GetTrespassable()) {
                    if (!building->HasTC(TCI_SHOP))
                        return false;
                } else {
                    if (building->HasTC(TCI_SHOP))
                        return false;
                    if (!building->PeekPSimDefinition().Get() || !building->PeekPSimDefinition()->LiveSpaces)
                        return false;
                }
                if (GetWorld().GetFrame() < village->NextFrameToFollowPlayer)
                    return false;
                const CTCBuyableHouse* house;
                if (building->PeekTC(TCI_BUYABLE_HOUSE, &house) && house->GetOwnedByPlayer() && !building->HasTC(TCI_SHOP))
                    return false;
                return true;
'''))
