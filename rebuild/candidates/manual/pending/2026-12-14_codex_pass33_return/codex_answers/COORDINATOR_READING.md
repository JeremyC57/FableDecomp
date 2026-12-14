# Coordinator reading of Codex's pass 33 answers

14 December 2026. Codex answered `QUESTIONS_FOR_CODEX.md` with `ANSWERS_FOR_CLAUDE.md` and the evidence files beside it. The files are unchanged from the upload (Pass33-Claude-Answers-and-Evidence.zip). No script from the package was run.

| Question | Answer | What follows here |
|---|---|---|
| 1. The 349 uncited units | No positive selection as a group | Opt-in only, each on its own evidence. The naming sweep never copies the whole respell directory. |
| 2. The 21 NOT_SAME units | Keep out of the rename sweep | Already excluded in `naming/NOT_APPLIED.tsv`. `NOT_SAME_21.tsv` records the reasons for later review. 00C1BC90 is held. 00C67AE0 is superseded by the joint build. |
| 3. Failed landing checks | Still open | 00447A40/00502170 inline copies, the particle family under 004A1CB0, BlockedNode 013D2D2C with 005BBF9D, and the vftable entries at 00B90270/00826420 stay open. They are not part of the naming sweep. |
| 4. Names | Keep the PDB names | 00C34320, 004046B0, 00448450, 00AF5090, 00AF5330, 00448380 and 00655180 keep their landed names. They already match `naming/NOT_APPLIED.tsv`. |
| 5. 0099A300 | Keep `??1CBaseClassNonCopyable@@MAE@XZ` | Already the landed name. The CAFile binders are excluded. |
| 6. 00ADE080 | Asm exception stays open | Codex cannot show that VC7.1 C++ or intrinsics cannot emit the sequence at 00ADE334..00ADE3B1. ASM_RULES needs that proof, so the row stays held. `obb/` holds the trial tables, the macro header draft and the portable twin test for a later attempt. |
| 7. The six extent rows | Each has separate following code | Keep the reported extents. When those rows land, record the following entries in the table of section 7 as manifest gaps. |
| 8. CSoundEvent vftable slots | Four sources in `event/` | Slots 1, 2, 3 and 11 (00C20FD0, 00C20FF0, 00C21000, 00C20FE0) can become rows. Names are descriptive, and the shared declarations, vftable and binders are checked together first. This is not landed yet. |
