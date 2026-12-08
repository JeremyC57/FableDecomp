# NFB14 follow-ups (2026-12-08)

Agent NFB14 answered all five of B's acctB_b12a17 / acctB_b12b19 lines in four landed runs, 18 rows, none held:
`batches/2026-12-08_landing_nfb14_{mapdesc,round,lsize,guid}`. 0x00C5E220 dsEnumDevices has no row yet (AGENT_NOTES.md has the SDK name).

Open, for a later NFB:
- AGENT_NAME_FIXES.tsv:
  - 0x004A9CB0's made-up self -> the J `_Rb_tree::_M_erase` (needs a port onto stlport/fable_set.h; it is also bound as `??1CCrimeSet@@QAE@XZ`);
  - 0x004AC140's made-up self -> the J `~_Rb_tree`.
  - The 0x00AE76E0 label line is applied (nfb14_guid record).
- AGENT_FLAGS.tsv:
  - uncertain identities (0x00513700, 0x00514210 / 0x00515660);
  - long / unsigned-long mix-ups in other rows' bindings;
  - functions with no manifest entry;
  - list::size stand-in labels;
  - the same `__GUID_` pattern at 0x012B8DC0.
- RN-NFB14-2 (proposal only): one definition of the landscape edge-strip enumerators (CLandscapeTesselatorBase.h opt-in v
  CLandscapeBackgroundPatch.h empty stand-in). The add-only `#ifndef` guard is not compile-tested.
