# Landing def71_lhopen (2026-12-09, account A, agent DEF71)

One row: 0x0083FB20 `?SetConnectionDetails@LHHttp2@LHNetworkLib@@...G@Z` -> `?Open@LHHttp2@LHNetworkLib@@...G@Z` (both PDBs carry both names; B's
body reading plus the link-order check: in Ego_r Open(string, port) sits directly before LHHttpHeaderStatus::Reset, where 0x0083FB20 sits).
No header or table change. Ruling RN71-1 (b): the second binder 0x0055F710 (`batches/2026-11-20_landing_p25_0055f710`) still calls
SetConnectionDetails and is left as it is; the address stays split until that row is respelt. Two NEQ pick-any copies (0x00567400, 0x00569140)
are in HEAD's object too.
