# R2 report, 2026-12-24 (paused, list not finished)
States and kits: PLAN.tsv, KITS.tsv. A little over half of the list has a final state; the rest is OPEN.
READY means: own function equal, no used copy and no class table worse than the landed text, compiled at e6ac49d7db with the header text in the patch.
Taken back from READY in the last pass: callers whose home still has another landed name, own names whose landed caller has no edit yet, and thin rows that bring a wrong class table or an unequal copy of their unit holder.
Headers: every changed header is opt-in and off by default, except CTCBase.h (RegisteredTCs protected), CNavigatorExternalInterface.h (AgentLists protected) and one guard in CManagedTextureData.h that acts only with two existing macros. Shown by comparing the header text with the new macros off, not by compiling all includers.
Unproven: tests; the full link; the twenty hand cases; 15 used copies without a home; descriptive names are not yet listed in descriptive_names.tsv.
