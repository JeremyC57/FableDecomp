# LF21_IPEQ_1: Six CIntelligentPointer<T> == CIntelligentPointer<T> instances (CThingBuilding, CThingAICreature, CThing, CThingObject, CThingTrackNode, CThingMarker) take the FableWin / Ego_r spellings their list<CIntelligentPointer<T> >::remove callers bind, five of them leaving the shared ?thingbuilding_ip_equal stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_IPEQ_1.tsv`, `logs/edits.patch`). Built at 51180ab2df. Gated at 51180ab2df: `KIT_LF21_IPEQ_1_GATES_PASS` (`logs/land_check.log`).

**Rows (6).** 0x0065D655 `??$?8VCThingBuilding@@@@YI_NABV?$CIntelligentPointer@VCThingBuilding@@@@0@Z` (was `?thingbuilding_ip_equal@@YI_NPAUCIntelligentPointer@@0@Z`), 0x0065D673 `??$?8VCThingAICreature@@@@YI_NABV?$CIntelligentPointer@VCThingAICreature@@@@0@Z` (was `?operator_eq_CThingBuilding_@@YI_NPAUCIntelligentPointer_CThingBuilding_@@0@Z`), 0x0065D691 `??$?8VCThing@@@@YI_NABV?$CIntelligentPointer@VCThing@@@@0@Z` (was `?thingbuilding_ip_equal@@YI_NPAUCIntelligentPointer@@0@Z`), 0x0065D6B6 `??$?8VCThingObject@@@@YI_NABV?$CIntelligentPointer@VCThingObject@@@@0@Z` (was `?thingbuilding_ip_equal@@YI_NPAUCIntelligentPointer@@0@Z`), 0x0065D6DB `??$?8VCThingTrackNode@@@@YI_NABV?$CIntelligentPointer@VCThingTrackNode@@@@0@Z` (was `?thingbuilding_ip_equal@@YI_NPAUCIntelligentPointer@@0@Z`), 0x0065D700 `??$?8VCThingMarker@@@@YI_NABV?$CIntelligentPointer@VCThingMarker@@@@0@Z` (was `?thingbuilding_ip_equal@@YI_NPAUCIntelligentPointer@@0@Z`).

**Headers.** none. Explicit instantiations of engine/CIntelligentPointer.h's same-type operator== (existing opt-in FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST).

**Basis: PDB spellings, each placed by its caller.** Ten byte-identical 30-byte bodies (0x0065D655 .. 0x007C2880) differ only by element type, so each address takes its name from the list<CIntelligentPointer<T> >::remove instance (landed, compiled from the shared headers) that calls it and binds the exact spelling (curbind, current sha); each name is in FableWin.pdb (three also in Ego_r.pdb). The symbol map has all six OPEN.
**Not taken.** The other four definers of ?thingbuilding_ip_equal@@YI_NPAUCIntelligentPointer@@0@Z (0x006A28A0, 0x00737310, 0x0074CB00, 0x007C2880) have no caller-bound proposal in RP1's table; they stay (4 definers left).
**Copies.** The five callers emit no copy of the operator (they call it out of line).
**Rows.** All six grade RELOCATION_MATCH (try at HEAD). Row-local CIntelligentPointer models leave.
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (7).** group 1 collision definers removed: ?thingbuilding_ip_equal@@YI_NPAUCIntelligentPointer@@0@Z (9 -> 4 definers: 0x0065D655, 0x0065D691, 0x0065D6B6, 0x0065D6DB, 0x0065D700); unresolved bindings resolved: 0x0065DDDB -> 0x0065D655, 0x0065DE8A -> 0x0065D691, 0x0065DF0F -> 0x0065D6B6, 0x0065DF94 -> 0x0065D6DB, 0x0065E09E -> 0x0065D700, 0x0065DE48 -> 0x0065D673 (group-2 wrong element type).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 0065d655 split_fixable -> agree_pdb; 0065d673 split_fixable -> agree_pdb; 0065d691 split_fixable -> agree_pdb; 0065d6b6 split_fixable -> agree_pdb; 0065d6db split_fixable -> agree_pdb; 0065d700 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Six CIntelligentPointer<T> == CIntelligentPointer<T> instances (CThingBuilding, CThingAICreature, CThing, CThingObject, CThingTrackNode, CThingMarker) take the FableWin / Ego_r spellings their list<CIntelligentPointer<T> >::remove callers bind, five of them leaving the shared ?thingbuilding_ip_equal stand-in, 6 rows, 6 tracker moves (LF3 kit LF21_IPEQ_1)`
- Body: `Six intelligent-pointer equality helpers used by the thing-list remove routines take their real names, each identified by the list type that calls it. Built at 51180ab2df: 6 tracker moves expected (EXPECTED_MOVES.tsv).`
