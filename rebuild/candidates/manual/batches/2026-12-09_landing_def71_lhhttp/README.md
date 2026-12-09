# Landing def71_lhhttp (2026-12-09, account A, agent DEF71)

B's queued `acctB_b13a1` LHHttp2 name fixes on A rows, 3 rows: 0x00840070 `?Close@LHHttp2@LHNetworkLib@@QAEJXZ` -> `...@@QAE?AW4LH_RETURN@2@XZ`;
0x0083F640 `?GetLocationPort@@YIGPAUS@@@Z` -> `?GetLocationPort@LHHttpHeaderStatus@LHNetworkLib@@QAEGXZ`; 0x00563410 keeps its self, its Close
declaration now returns LH_RETURN.
- Header: engine/LHHttpHeaderStatus.h (also carries B's opt-in), add-only `FABLE_RETAIL_LHHTTPHEADERSTATUS_GETLOCATIONPORT_DECL_ONLY`; PPID.txt.
  B's includer 0x008411D0 regraded read-only by the agent: PASS, and its pick-any GetLocationPort copy is EQ at 0x0083F640.
- Table: 1 delete (`?Close@...@@QAEXXZ`, census: only 0x00563410 declared it void).
