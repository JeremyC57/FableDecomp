// CAIStateGroup_GoToPub::GetSeat(CThing* table, const CCharString* text) -- the inline body: seat the creature at the given tavern table
// (scripted path), else at a random free table of its pub. Ego_r.pdb / FableWin.pdb ?GetSeat@CAIStateGroup_GoToPub@@IAE_NPAVCThing@@PBVCCharString@@@Z;
// retail 0x009482A0 is its out-of-line copy. Retail's Update 0x0094AB00 expands the unscripted path (both default arguments), so the body
// must be visible to it; per-row objects emit the out-of-line copy as a pick-any COMDAT.
// Users (route R-LNK2005-HEADER, pass 33 rows kit g13, 2026-12-14): the owner row 0x009482A0 and the Codex pass 33 row 0x0094AB00
// CAIStateGroup_GoToPub::Update (its row-local copy of this text moved here).
// Include after engine/CAIStateGroup_GoToPub.h, CTCTavernTable.h, CTCThingOwner.h, CThingObject.h, ThingAlive.h, GFRandom.h and
// GFDebugPDynamicCast.h with the user's FABLE_RETAIL_* configuration (the body names their members only).
#ifndef FABLE_ENGINE_CAISTATEGROUPGOTOPUBGETSEAT_H
#define FABLE_ENGINE_CAISTATEGROUPGOTOPUBGETSEAT_H

inline bool CAIStateGroup_GoToPub::GetSeat(CThing* table, const CCharString* text)
{
    if (table && text) {
        PTable = CIntelligentPointer<CThingObject>(GFDebugPDynamicCast(table, (CThingObject*)0));
        CTCTavernTable* tc_tavern_table;
        if (PTable->GetTC(&tc_tavern_table) &&
            tc_tavern_table->GetSeat(GetCreature(), Pos, RHSet, ActionPointIndex, SeatIndex, text)) {
            {
                CIntelligentPointer<CThing> tankard(tc_tavern_table->GetTankard(SeatIndex));
                PTankard = tankard;
            }
            return true;
        }
        ActionPointIndex = -1;
        return false;
    }

    std::list<CThingObject*> tables;
    CTCThingOwner* tc_thing_owner;
    if (IS_THING_ALIVE(PPub) && PPub->GetTC(&tc_thing_owner)) {
        const std::list<CIntelligentPointer<CThing> >& objects = tc_thing_owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::const_iterator object_it = objects.begin();
             object_it != objects.end(); ++object_it) {
            if (IS_THING_ALIVE(*object_it) && (*object_it)->HasTC(TCI_TAVERN_TABLE))
                tables.push_back(GFDebugPDynamicCast((*object_it).Get(), (CThingObject*)0));
        }
    } else {
        return false;
    }
    if (tables.empty())
        return false;

    PTable = CIntelligentPointer<CThingObject>((CThingObject*)0);
    while (!tables.empty()) {
        long index = GFRandom(tables.size(), GetPWorldSeed());
        std::list<CThingObject*>::iterator table_it;
        for (table_it = tables.begin(); table_it != tables.end(); ++table_it) {
            if (index == 0) {
                PTable = CIntelligentPointer<CThingObject>(*table_it);
                break;
            }
            --index;
        }
        CTCTavernTable* tc_tavern_table;
        if (PTable->GetTC(&tc_tavern_table) &&
            tc_tavern_table->GetSeat(GetCreature(), Pos, RHSet, ActionPointIndex, SeatIndex, 0)) {
            PTankard = CIntelligentPointer<CThing>(tc_tavern_table->GetTankard(SeatIndex));
            return true;
        }
        tables.erase(table_it);
    }
    ActionPointIndex = -1;
    return false;
}

#endif // FABLE_ENGINE_CAISTATEGROUPGOTOPUBGETSEAT_H
