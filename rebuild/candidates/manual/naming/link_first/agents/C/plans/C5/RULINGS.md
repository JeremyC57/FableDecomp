# Rulings on C5's plan (coordinator of account C, 2026-12-23)
1. Order: blocks/ first (header opt-ins off by default; blocks/new are the 20 new headers), then rows/, then the renames of VT_ACCEPT_LINES.tsv in the same kit as their callers.
2. SOURCE.tsv decides per row between C's text and A's (name_risk/research/RS3/for_c). For 0x009826D0 C's text is used, for 0x00994400 and 0x00AB5FA0 A's.
3. A row whose edit adds a destructor copy that is not retail's (`COPY DIFFERS`) is not shipped as finished. First try to remove the copy; if it was there before the edit too, the row may go and the README counts it; if the edit adds it, the row waits.
4. rows/local_bases (7 tables): not used. They add class models to a row, which the owner's rule forbids; the declarations go into shared headers as opt-ins.
5. The CPSCSingleSprite block waits for B's CPSCSplineBase.h (plan K3_10).
6. 0x00BC64F0 with 0x00BC67D0: one unit, after B has released 0x00BC67D0.
7. The CreateFile0 / CreateFile1 lines of descriptive_names.tsv are removed in the kit that names CFileManager's methods.
8. Fault in the blocks (found by builder CB2, 2026-12-23): the class table switch also hides a non-virtual overload that the switch does not declare again. CEngineResourceManager.h: `FrameEnd()` (put back in C_COMP_1). CEngineInternalPrimitiveMeshBase.h: `GetBoundingSphereRadiusWorldSpace() const` (to be put back in C_IPRIM). CNavigatorAStar.h: two `CalculateNavigableWidthOfLine` (open; put them back in the kit that uses the block).
9. engine/CGraphicFrame.h is free since 2026-12-23 and claimed by C: add-only opt-in for 0x00B2B820; B_OWN_4 comes on top later.
10. 0x009B0470 (from B): the class table of CDefinitionManager 0x0129B28C has three slots, HEAD's local model writes one (?v00@CResourceList). The third is _purecall: InitAndCompile is pure (both PDBs have the overrides). CResourceList needs the virtual destructor and HandleFailedAllocation, CDefinitionManager the virtual destructor and a pure InitAndCompile. B's plan O2_12 gives 0x009B02E0 the same table.
