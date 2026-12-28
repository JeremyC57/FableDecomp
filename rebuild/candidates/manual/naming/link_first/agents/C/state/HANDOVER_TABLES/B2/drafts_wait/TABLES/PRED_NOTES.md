Notes on 00ef6f40 00ef6fe0 00ef7060 (no trials of the present lane; all from the earlier hand-over)
1. The own functions are equal in every form tried; only the used copies ??_G of And3 (home 00ef5b80, 53 bytes, calls ~And2) and ??_G of And4 (home 00ef6e40, ~And3 and ~And2 expanded) are wrong.
2. No single inliner setting for the whole object gives both; that is all that was tried (no regions with a helper).
3. Tables: 00ef6f40 stores 012e1b70 (And2) and 012f6628 (And3); 00ef6fe0 012c32f0 (CIsThingAlive) and 012f6780 (And4); 00ef7060 012f6780 and 012f678c (And5). All have 3 slots, slot 0 is the ??_G.
4. Function sizes: 00ef6f40 85, 00ef6fe0 52, 00ef7060 78 bytes. 00ef87d0 (also a row of the present lane) stores the And2 and And3 tables too.
5. There are no objects or sources of trials to hand over.
