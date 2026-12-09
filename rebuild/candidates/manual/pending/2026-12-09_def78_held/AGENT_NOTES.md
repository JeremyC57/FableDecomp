
## 2026-12-09 coordinator relay: owner rule change (main 7fb1bb63be)
- Account B has stopped. Its rows are no longer locked or reserved: UNMATCHED_ROWS.tsv, B pools and B-landed batches no longer block a row.
- The ownership check still runs, and any B hits are listed in OWNERSHIP.txt.
- B's headers are ordinary shared headers now. Changes stay add-only where possible and are proven by ppid.
- tos landed at 0750fcc2be.
- Scope is unchanged. The brief's separate "no CSal* / CCoda* row" line is not lifted by this message, so I keep it.

## DEF78 runs (2026-12-09)
- **tos (0x009E2560)**: nf303 pull plus the self respell to CPersistTraitsSLONG::TransferOut. Closed and reported; landed at 0750fcc2be per the coordinator.
- **gsm (0x0043151D)**: the nf291 self port. Closed and reported.
  - Three add-only opt-ins; pick-any island (F-DEF78-1).
  - The grade overlay x/gov_gsm (a full include copy plus the three HEADERS files) is deleted. Rebuild it from HEADERS and wt_T1B2's rebuild/include to regrade.
- **bsr (F-DEF77-2)**: the four propagated BoughtSomething selves plus binder 0x0074E560. Closed and reported.
- **Not started (context budget):** scope 3 (0x009F0E30 / 0x009F0D90 / 0x009F1560) and scope 4 (qcand, 0x0070A570). See HELD.tsv.
- **Tools added:** clx.py, fdis.sh, pubmap.py, findpat.py, ppidnorm.sh. chain.sh now sources the wine env and runs pkland.
- **Lesson:** write RESULTS.tsv before the chain. pkland and land_check read it, and the first bsr chain lacked it.
