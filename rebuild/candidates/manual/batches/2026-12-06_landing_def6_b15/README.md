# DEF b15: CPlayer::InitModeTakePhotojournalScreenshot (2026-12-06, Account A)

0x00636A80, RELOCATION_MATCH strict headers + strict leaf, test passing; landed after the round-six runs openphotojournal and
removefrominterface: its callees 0x0055DDF0 OpenPhotojournalCapture and 0x00A0D2D0 RemoveFromInterface each equal the self of the respelt
row. The `OpenPhotojournalCapture 0055ddf0` binding (TABLE_CHANGES.tsv) was added by vland at landing; no address gains a second spelling.
