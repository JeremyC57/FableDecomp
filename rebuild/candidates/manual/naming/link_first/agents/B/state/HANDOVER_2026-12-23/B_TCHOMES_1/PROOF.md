# B_TCHOMES_1: address proof (B7, 2026-12-23), read from Fable.exe: the address stands in this slot of the class table with this RTTI name
004d959d OnKill@CTCObstacle                  0x0123E28C slot 14 (CTCBase slot 14 = OnKill)
0073b110 OnCreate@CTCCreatureModeManager     0x01268854 slot 4
0073b120 InitialActivate@CTCCreatureModeManager 0x01268854 slot 5
007b7a70 FrameUpdate@CTCOverheadDisplay      0x0126DA94 slot 9
008b8900 Clone@CCreatureAction_LeapLong      0x0127A9EC slot 11
004db03c GetInterfaceType@CTCSmashableBase   slot 21 of 0x0127185C (CTCSmashableBase itself), 0x0124017C (CTCSmashableBarrier), 0x01240BA4 (CTCSmashableWindow)
007710f0 GetInterfaceType@CTCDegradableBase  slot 21 of 0x01287F2C (CTCDegradableBase itself), 0x0126A6A4 (CTCDegradableBarrier)
Barrier or Base: Ego_r.pdb and FableWin.pdb have the function for the Base class only, none for Barrier or Window; retail's Base table holds the address itself, so Barrier inherits it. The landed Barrier names were taken from a derived table.
Names: all seven in Ego_r.pdb and FableWin.pdb.
Sources with an old name outside the home: 004dc6fe (GetInterfaceType@CTCSmashableBarrier). reloc_bindings.tsv has no caller line for the seven.
No shared header yet: CTCObstacle.h, CTCOverheadDisplay.h.
