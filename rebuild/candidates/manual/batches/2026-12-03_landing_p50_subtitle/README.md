# park50 continuation landing (2026-12-03): size-mode header bodies for 0x00490494 and 0x0064A9C8 (audit fixes of account B's rows)

One landing, two runs (batches `2026-12-03_landing_p50_subtitle` and `_guildseal`). Hand-backs:
`pending/2026-12-03_park50_continuation/{SUBTITLE,GUILDSEAL}/` (porter P50AUDIT); rulings R1-R3 confirmed by the coordinator
(`RULINGS_TAKEN_P50AUDIT.md` there).

## Rows

- 0x00490494 `CSubtitleRenderer::DrawPreparePrimitivesForEngine`: the size pragma no longer wraps the includes. The header inline
  `CUserProfileManager::IsSubtitlingEnabled` gets its size-mode body from a new add-only opt-in in engine/CUserProfileManager.h
  (`FABLE_RETAIL_CUSERPROFILEMANAGER_SUBTITLING_SIZE_BODY_P50`, nested in the SUBTITLING block; the nf184 CAnimInit shape). Object
  byte-identical to HEAD's; the four other SUBTITLING rows OBJ EQUAL with the new header.
- 0x0064A9C8 `NPlayerGui::CDrawGuildSeal::DisplayNextMessage`: the row-head pragmas and the ty toggle around the includes go; the
  `bitset<274>::test` speed body comes from a new late-include opt-in in stlport/fable_thing_bitset.h
  (`FABLE_RETAIL_STLP_THING_BITSET_TEST_SPEED_LATE_P50`, `#error` unless the declaration opt-in is set). Leaf raw EQUAL; test EQ at
  0x00410DE0 (63), CThing::HasTC EQ at 0x004118C0 (58); the two other includers OBJ EQUAL.

Gates: lander 2 landed, 0 held; tracker 0 moves (expected 0); pk 0 leaf-referenced NEQ; witness 4 of 4 controls. Purity genuine.
The stale wfm3 pool 1 claim (round closed 2026-12-01) was released so the pre stage could take 0x00490494.
