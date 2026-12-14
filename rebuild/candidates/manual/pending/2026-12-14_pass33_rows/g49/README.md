# Pass 33 rows g49: findings for the rows of this agent's batch that did not reach a gated kit (2026-12-14)

Findings only: no kit and no landing files. `FINDINGS.tsv` has one line per row: what was tried, the measured blocker, and the next
step. `probes/` holds the probe sources the lines cite, so the next pass can start from them. None of them is a landing file.

| Row | Result |
|---|---|
| 0x00A86B10 | Held. The vtgate2 blocker is cleared by g40 (landed). The pk NEQ is the wrong table line `??0?$CArray@G@@QAE@ABV0@@Z -> 0x00A87090` (witness 0x00A86B30; the CArray copy is the 19-byte wrapper in gap 0x00A870F0), and moving 0x00A86B30 off it DIFFs (367v409) on the shared headers. |
| 0x0065A5BB | Held. Re-authored on shared headers, leaf SAME with /EHsc. One gained pick-any NEQ remains (HasTC 0x004118C0, 8 B v 58 B, structural), identical to the copy landed 0x0065A41C emits: this needs a 2026-11-24 ruling. |
| 0x00A7A8D0 | Held, measured only: vtgate2 BAD on 10 slots whose landed rows carry stand-in spellings, plus a pk NEQ and 2 LNK2005 owners. A family respell first. |
| 0x00C22A00 | Held, measured only: a libpk family respell (dtor, ctor 0x00C23C10, vftable 0x012B3820, binders 0x00C22520 / 0x00C44F80). Codex marks its caller drafts as not ready. |

The rows that did land as kits from this batch: g40 (0x00A86100 respell), g41 (0x00879900), g42 (0x00509A20), g43 (0x00605CE0 + 0x006178F0),
g44 (0x00446EF0 + 0x00447A40 + 0x00447D90).
