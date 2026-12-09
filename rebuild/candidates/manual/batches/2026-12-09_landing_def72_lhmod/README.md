# Landing def72_lhmod (2026-12-09, account A, agent DEF72)

Header ports of two rows off their row-local models (DEF71 debt): 0x00840070 `LHHttp2::Close` and 0x00563410
`CTCHeroOnlineScoreboard::AbortWithMessage`. Selves unchanged; no tracker move.
- Header: engine/CTCHeroOnlineScoreboard.h, add-only `FABLE_RETAIL_CTCHEROONLINESCOREBOARD_ABORTWITHMESSAGE` (stacked on sbclan's opt-in); PPID.txt.
- Table: delete the made-up `?get@CHttpScopedPtr@@...` -> 00564b80 (census: only binder), add `?get@?$scoped_ptr@VLHHttp2@LHNetworkLib@@@boost@@...`
  -> 00564b80 (witness 00563410); the stand-in `??1LSocket@@QAE@XZ` -> 008f9780 keeps its line with the witness moved from 00840070 to 0090b080
  (that row still binds it; T3 nf308 LSocket family stays open). 0x00840070 now references `??1LSocket@LHNetworkLib@@QAE@XZ` and
  `?Close@LSocket@LHNetworkLib@@QAE_NXZ` (both PDBs; already in the table).
Inferred: the `boost::scoped_ptr<LHHttp2>::get` spelling at 0x00564B80 is the template's form with the instance type from this caller alone.
Flag left open: the stale `SetConnectionDetails // 0x0083FB20` comment in engine/LHHttp2.h.
