# B_TCHOMES_1: seven homes that ED1's kit E1_TABDTOR_2 (A) waits for. No hurry; small kit, may join another kit of B7.
Rows are claimed for B (ED3 class tables). The names below stand in Ego_r.pdb, FableWin.pdb AND Ego_d.pdb. The address of each still has to be proven by the class table slot (two sources).
004d959d  ?OnKill@CTCObstacle@@UAEXXZ                       now ?ReleaseDefaultPoolSurfaces@CPoolSurfaceOwner_004d959d@@QAEXXZ
0073b110  ?OnCreate@CTCCreatureModeManager@@MAEXXZ          now extern "C" forwarder
0073b120  ?InitialActivate@CTCCreatureModeManager@@MAEXXZ   now extern "C" forwarder
007b7a70  ?FrameUpdate@CTCOverheadDisplay@@UAEXXZ           now ?vfunc_9@CTCOverheadDisplay@@QAEXXZ
004db03c  ?GetInterfaceType@CTCSmashableBase@@UBE?AW4ETCInterfaceType@@XZ   now ...@CTCSmashableBarrier@@ (see check in the PDBs: does Barrier have its own function?)
007710f0  ?GetInterfaceType@CTCDegradableBase@@UBE?AW4ETCInterfaceType@@XZ  now ...@CTCDegradableBarrier@@ (same question)
008b8900  ?Clone@CCreatureAction_LeapLong@@UBEPAVCCreatureActionBase@@XZ    now ?Clone@CCreatureAction_LeapLong@@QAEPAUCBase_0062f3b0@@XZ
Rule: the home and all callers/binders of the old name in one kit; find them with the callers list and the orphan check. Class tables outside the kit that take the new name: A's (ED1).
