# SR28_LEFT: rows of the list that need no kit of their own (6 rows)

No edit is planned here. Every other row of the list is in OWNNAMES_SINGLETON, OWNNAMES_DELDTOR_1, OWNNAMES_DELDTOR_2 or OWNNAMES_PLAIN. Nothing on the list is unprovable or needs a ruling.

| row | why it is here |
|---|---|
| 0092da20 | in kit B_LINK_ROWBUGS_2 already |
| 00c21f30 | sheet LIBPK_RETURNEVENT (name, draft and caller checked against HEAD 5af3fec296: still valid) |
| 00656d0b | sheet GUILDSEAL_QUEUE |
| 00809210 | sheet FILTER_SHOTFIRED; its remark that 006a81f0 is a follow-up is done by OWNNAMES_PLAIN |
| 008e60d0 | sheet ROUGHAREA_BIND3 |
| 007fdb10 | settled by ROUGHAREA_BIND3 without an edit |

## A better name for 007fdb10, not needed for the link
The symbol map has it at P1: CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase, vector<CThingCreatureBase*>, CFilter_Bind3<IsNotList, IsWithinArea, IsAffectedByObstructions> >, the last filter
in the anonymous namespace. The text of 008e60d0's draft with these three filters would do. After ROUGHAREA_BIND3 it is the only owner of the stand-in name, so nothing waits for it.

STATUS: NO KIT NEEDED
