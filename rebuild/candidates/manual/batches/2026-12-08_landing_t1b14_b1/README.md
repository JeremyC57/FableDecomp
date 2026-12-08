# Landing t1b14_b1 (2026-12-08): 0x0052AD00 CThingMarker::Alloc

Agent T1B14 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B14.md`), coordinator account A. Agent README: AGENT_README.md.
The row was one of the seven T1B3 held rows (`pending/2026-12-08_t1b3_held`); T1B14 retried it.

## The row
- New row, 69 bytes. It grades RELOCATION_MATCH + test PASS under strict headers and strict leaf.
- The form is plain `return new (false) CThingMarker;`. It uses the opt-ins of the landed 0x0083D460 Create row plus FABLE_RETAIL_CTHINGMARKER,
  which already declares Alloc in engine/CThingMarker.h.
- No header change (HEADERS_TOUCHED.txt). ppcheck same; relsym 0 problems (logs/).

## Landing (batch_template)
- vland: 1 win; objcheck9 0 bad.
- reloc_bindings: 0 added, 0 deleted, 0 respelt. Multi-target lines: 21 -> 21.
- Tracker: exactly one move, 0x0052AD00 agree_pdb unlanded -> landed.

## Pick-any (the 2026-11-21 case)
- The row emits 4 NEQ copies, each reached through a vtable and none referenced by the leaf:
  - `~list<CTCBase*>` 0x004CC220;
  - `~CThingPhysical` 0x006A5D50;
  - `~CThingGameObject` 0x00838A00;
  - `??_GCThingGameObject` 0x005298C0.
- Each is bound at HEAD and symeq to the copy that the landed 0x0083D460 object already emits (logs/SYMEQ.txt).
- They are booked in `naming/T3_PORT_QUEUE.tsv` under tag t1b14_b1 (T3_PROPOSED.tsv here).
