# run lhopen (agent DEF71, 2026-12-09): 0x0083FB20 self SetConnectionDetails -> LHHttp2::Open(const string&, unsigned short) (queue line acctB_b13a1) -- NEEDS RULING RN71-1 BEFORE LANDING

**Not clean by itself: the address stays split.** Its other binder, 0x0055F710 CTCHeroOnlineScoreboard::ResetAndOpenHTTPAndPrepareRequest, is a B-landed row (batch
2026-11-20_landing_p25_0055f710) that calls `SetConnectionDetails`; I did not touch it. After this run the self and B's binder 0x008411D0 agree on Open, and the table keeps the
line `?SetConnectionDetails@LHHttp2@...` -> 0083fb20 (witness 0055f710) until that row's one-word call change. The comment `SetConnectionDetails // 0x0083FB20` in engine/LHHttp2.h
(`_SCOREBOARD` block, used by 0x0055F710) goes stale. Ruling asked: RULINGS_NEEDED.tsv RN71-1.

HAND_TABLE_CHANGES and TABLE_CHANGES are empty. No header change. SELF_SYMBOLS: 1 line (no line at HEAD). relabel.tsv: 0083fb20 -> LHNetworkLib::LHHttp2::Open. Base e7eb469b38.
Row (rowchk: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line, no open claim): 0083fb20.
RESULTS old -> new: `?SetConnectionDetails@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@ABV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@G@Z` ->
`?Open@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@ABV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@G@Z`. The row defines the member the header already declares under
FABLE_RETAIL_LHHTTP2_HELPERGETDOCUMENT (B13A). Bytes unchanged.

## Evidence
- Both PDBs have both names. Body: Ego_r.pdb 0x0084E950 / FableWin.pdb 0x029E7210 Open(string, port) assign the host, store the port and call Open(); SetConnectionDetails
  (Ego_r 0x0084E040, FableWin 0x029E71D0) returns 0 without Open() (B's reading, queue line; not re-disassembled by me).
- Independent check (mine), link order: Ego_r has ... GetLocationPort 0x0084E800, GetHeader, **Open(string, port) 0x0084E950**, LHHttpHeaderStatus::Reset 0x0084E980,
  LHHttpHeaders::Reset, LHHttp2::Reset, Close; retail has Open() 0x0083F9B0, **0x0083FB20**, LHHttpHeaderStatus::Reset 0x0083FB60, LHHttpHeaders::Reset 0x0083FBC0 ... LHHttp2::Reset
  0x0083FF80, Close 0x00840070. Ego_r's SetConnectionDetails 0x0084E040 sits directly before SetProxySettings (retail 0x0083F870), not here.
- The PDBs spell `U?$char_traits`; the repo binds STLport `V?$char_traits`.

## Gates (evidence/)
- Non-strict and strict RELOCATION_MATCH PASS at head, new, after; new strict adds one WARN STANDIN_LEAF (the catalog label still says SetConnectionDetails until the relabel).
- relsym 0 problems. pk: 1 EQ, 2 NEQ, 21 NOADDR -- the two NEQ (`append<char*>` 0x00567400 reach-only, `_M_assign_dispatch<char*>` 0x00569140 leaf-referenced) are in the HEAD object
  too (lc pk_head: same two lines; the object text is unchanged apart from the leaf symbol). postsim 0 holds. purity genuine. passchk 0 bad. ppcheck same. vtgate2 OK.
  witness 1 line + 1 leaf reproduced. land_check pre PASS, rest PASS.
- Tracker (main): no move (0083fb20 is split_unknown before and after).
