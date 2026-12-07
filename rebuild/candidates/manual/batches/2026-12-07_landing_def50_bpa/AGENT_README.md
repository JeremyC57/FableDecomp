# runs/bpa (DEF50): R48-3 category B, the 6 frame-pointer rows with no NF364 block (no header change)

Rows: 0x0041DC9D 0x0047E651 0x0047F30F 0x00584B86 0x005A45F6 0x005A731F. No row's own code changes (leaf disassembly identical); no self,
table or relabel change; 0 tracker moves. Independent of bpb.

## What changes
- The file-wide `#pragma optimize("y", off)` is scoped to the row function (`y off` before it, `y on` after), so the TU's pick-any copies
  (the CActionParam `??_G`, `list<CActionParam*>` insert / _M_create_node, `operator new(size_t, void*)`, ...) build frame-pointer
  omitted as retail's.
- The CActionParam inline-dtor opt-ins the TU needs (`..._SLONG_INLINE_DTOR_PASS27` / `..._ULONG_INLINE_DTOR`), as DEF49's batch A.

## Gates (evidence/)
- Grades: 6/6 RELOCATION_MATCH PASS non-strict and strict headers + strict leaf, HEAD and new (GRADES.txt).
- relsym 0 problems. ppcheck same 6/6.
- pk_all vs HEAD: 0 NEW NEQ on every object; NEQ drops 4-9 per object. CActionParam ??_G copies simulated at the retail addresses: HEAD
  0 EQ, new all EQ; 0 EQ->NEQ transitions on any symbol (PROBE_TRANSITIONS.txt).
- vtgate2 (stock): new 6/6 GATE2 OK, HEAD 6/6 BAD.
- R52-1: one link of the 6 new objects, both orders: 0 LNK2005 (HEAD: 0). No stand-in kept.
- R41-1: no binding or header change, so no other landed object changes.
- Tracker 0 moves; witness: every table line of these rows reproduced (../WITNESS_control_all_runs.txt).
- Left out (HELD.tsv): 0x005A3E47 / 0x005A79E6, the same recipe works (leaf same, copies EQ) but both rows are HEADER_POLICY under strict
  headers at HEAD (a local CThingPlayerCreature where engine/CThingPlayerCreature.h exists, a BEH-lane header).
