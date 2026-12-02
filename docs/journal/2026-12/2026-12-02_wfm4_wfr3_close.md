# 2026-12-02: wfm4 closest rows done; wfr3 naming round closed

## wfm4 (the 12 closest unmatched rows)

All 12 landed: ENEMY, SFX, SCRIPTS x2, COVER, OPIN, EAX, NAVQT, SPELL, AUDIO, STAM, TFM. TFM (new row 0x0098E7D0 `CThreadedFileManager::CloseAllStreamsForFile` on seven owner ports) landed with a follow-up (TFM_R3) that corrected the 0x009901D0 `_M_lower_bound` table lines (ruling R-WM4TFM-2). Hand-backs: `rebuild/candidates/manual/pending/2026-12-01_wfm4_handback/`.

## wfr3 (naming-queue round, closure pools C07-C28 + TAVERN / DEFG)

Every pool was ported, checked by an independent verifier, and landed by the coordinator where cleared. C27 had no ready rows. agree_pdb went from 32,977 (after STAM) to 33,015 after C28.

Rulings this stretch (in each pool's COORDINATOR_RULING.md): C16-R1 no (stand-in conversion operator), C17-R1 no (gained definer duplicate), C19-R1 yes (one CPersistTraits family member may close alone with no header edit; added to BRIEF_NF_BATCH.md), C22-R1 hold / C22-R2 yes (NF531-2), C24-R1 / R2 yes, C25-R1 no (changed /alternatename line), C26-R1 wait for F10 / C26-R2 debt, C27-R1 no (gained duplicate vs strong specialization), C28-R1 yes (NF531-1 read after the batch's own table deletes).

Coordinator hand fixes: C17 0x005BC5C6 row-local C2DVector swapped for engine/C2DVector.h at landing (object identical).

## Resume

Open follow-ups from every pool are in `rebuild/candidates/manual/pending/2026-12-01_wfr3_handback/WFR3_NEXT_ITEMS.tsv` (held rows with their reason, header-lane items, ready header ports). Each pool's FOLLOWUPS.tsv has the exact declarations.
