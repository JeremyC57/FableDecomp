# K_LAST_1 the last open names of the original lists that B can close alone: READY, 15 rows; graded and tested 2026-12-23 (SR28)

Builder: B4 (k after B_LIBPK_1). Texts: `<plans>/src2/<addr>.cpp`; lines: `<plans>/K_LAST_1_lines.tsv`.
New header (one, for 006d41f0): `<plans>/newh_K6/engine/CCharString_TextEqualsExpanded.h`. No edit of an existing header.

- **00a787d0** closes 00a819b0 (shared CNavNavigableLeafNode.h). **00c46c40 00c46c60 00c46c80 00c46ca0** close 00c466b0; change all four together (SRegionLookupKey).
- **00c5c130** `sal_levelToGain`, thin row of 00c5ca60; one-source:gamecoda-sdk, descriptive line needed (text as in `<lane>/DESCRIPTIVE.tsv`). The name is a file static; static_self True, the step goes on with 00c54ae0 beside it.
- **00c449a0** closes 00c3d0d0; its own name stays. **00b88ed0** closes 009bf5e0; the lines of C_COMP_1 are kept.
- **00bd91c0 00bd9200** = CCache constructor / destructor of CEngineInternalPrimitiveAnimatedMesh (one PDB, FableWin; note it).
- **0090ba50 0090ba20** = LHNetworkLib::DatagrammPacket `??_G` / `??1` (one PDB, placed by object and layout: placement_guesses.tsv lines). 0090ba20 is a thin row of 0090ba50; build both together.
- **00c46c80 00c46ca0** need descriptive lines (new own names in the style of the landed class).
- **0090f110** calls 00a01b50 right (closes only with 00699090 of C). **006d41f0** (whole plan K6_TEXTEQ, do not build that separately). **00a3f470** corrects only its call of 0099eae0; its own name stays (ruling of main).

Checks: 15 RELOCATION_MATCH; 15 landed tests PASS (00bd91c0 and 00bd9200 again after their last edit); uc 0 STOP 0 LOOK, ln 0 differing copies; closes/spl: no name newly split; selpick 0 STOP 0 LOOK; vtpre OK; clash6b 0 STOP (its HEAD lines for 00a3f470 and 00c449a0 are old debt); lmpre 1 new model, OK: DatagrammPacket has no header, three landed rows model it file-locally too.
