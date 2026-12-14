# Landing csoundevent_slots (2026-12-14): CSoundEvent vftable slots 1, 2, 3 and 11

Prepared and gated by the slots agent (`pending/2026-12-14_csoundevent_slots/`, copied here as AGENT_README.md). Landed by the
coordinator (account A) with that folder's `land_check.sh`, run in the shared tree (`land_slots.log`).

- New Option S thin rows of owner 0x00C213C0: 0x00C20FD0 ResetLevel, 0x00C20FE0 QueryAudible, 0x00C20FF0 SetUserGain,
  0x00C21000 SetPlaybackParameter. The unit grows from 26 to 30 rows. The names are the ones the header and tables already carried
  (descriptive; the LHA::CEngine name evidence and 16 proposed renames are in the agent's NAME_REVIEW.md / NAME_FIXES.tsv, not applied).
- Catalog, manifest, oracle and boundary-start entries: 4 each (`logs/new_rows.log`).
- self_symbols: the stale ResetLevel line of 0x00C20DF0 is removed (the row is RestartPlayback since 9ef4a61a93).
- Regrade, strict headers + strict leaf: 30 / 30 RELOCATION_MATCH with test PASS (`logs/vland.log`).
- Window rows, callers and funclets, strict leaf: 43 / 43 (`logs/vland_window.log`).
- pk_all: 870 EQ, 30 NOADDR, 0 NEQ (`logs/pk/`).
- s_unit_check: owner 0x00C213C0 OK. The 3 failed units (0x008FEB97, 0x008FF271, 0x00981410) are unrelated and already failed at
  landing c33_csoundevent.
- vftable 0x012B3674: 12 of 12 slots defined by rows, BAD 0. Real VC7.1 link of 32 objects: rc 0, no LNK2005/LNK1169.
- Tracker: 0 status moves as expected; the four addresses go landed n -> y (agree_descriptive).
- Booking: none of the four is listed in UNMATCHED_ROWS, UNMATCHED_NOW or pass 32 RESERVED.
