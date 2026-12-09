# Landing def72_sbclan (2026-12-09, account A, agent DEF72)

Header port of two rows, 0x0055E850 `CTCHeroOnlineScoreboard::GetCachedClanLogosAsString` and 0x0055EA80 `GetCachedMemberLogosAsString`, off
their row-local models (DEF71 debt). Selves and undefined symbols are unchanged, so there is no table, relabel, catalog or T3 change.
- Header: engine/CTCHeroOnlineScoreboard.h, add-only `FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CACHEDLOGOS` (declares the two private members); PPID.txt.
- Strict grade moves from HEADER_POLICY warnings to RELOCATION_MATCH PASS. No tracker move.
Inferred: the file-name buffer is written `wchar_t[262]` (the landed sibling 0x0055FC90's form); the bytes fix only the 524-byte frame.
