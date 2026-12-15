# Codex answers to the 2026-12-15 questions (filed 2026-12-15)

Codex's reply to `work/Codex-Questions-2026-12-15.zip` (nine questions after the pass 33 landings). `ANSWERS.md` is Codex's text;
the q* folders hold its candidate sources, diffs and evidence, read as data. Nothing here has been run or landed by this filing.
Each candidate goes through the coordinator's full gates as a kit in `../2026-12-15_advisor_work/` before it lands.

| Q | Codex result | Coordinator action |
|---|---|---|
| 1 | 0x00A7A0A0: no argument-only spelling with the landed `^` ctor; the PASS32 two-assignment CNavRegion header body gives all three ORs, the load XOR and the 62-byte standalone XOR body from one text. Codex: keep the hold (owner 0x00A78680 needs an ownership decision and a real link). | Kit attempt: owner 0x00A78680 to the header body (pick-any), then the row, under full gates with a real link. |
| 2 | 0x005B9641: drop the TU's RELEASEDATA define (default dtor, /Gr /Os). 0x0070E2A0: new off-by-default switch FABLE_RETAIL_SKELETAL_INLINE_RELEASE_Q2. Both give 44-byte destructors. Open: which of 0x005BA0CC / 0x005BA0F8 / the jumps at 0x005BA4E5 / 0x005BA4F1 are destructors v ReleaseData. | Kits, with the identity question settled before landing. |
| 3 | 0x00A77A10 / 0x00A77C30 port with existing nav-header switches (no header edit). | Kit. |
| 4 | Exact GameCODA build not identified; SDK evidence stays membership and signatures. | None. |
| 5 | `q5/IDENTITY.tsv`: 39 entries, 10 actionable (e.g. 0x004B73A0 CQuestManager::CBoast copy; 0x00A4EF90 C3DAnimationStats::GetAllEventNames). | Naming queue. |
| 6 | 0x009AD350 = `?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@K@Z` (Ego_r + FableWin); held AddDefClass draft has 16 differing bytes (ESI / EDI). | Kit for 0x009AD350; AddDefClass stays out. |
| 7 | ImeUi tests that include the real unit with test-only import stripping. | Kit. |
| 8 | 0x00D0FE80 (2,921 B) and 0x00D109F0 (3,890 B) are separate functions the partition already lists as missing code-pointer starts. | Recorded; rows stay on the object-mode hold. |
| 9 | No revised section 3 units. | None. |
