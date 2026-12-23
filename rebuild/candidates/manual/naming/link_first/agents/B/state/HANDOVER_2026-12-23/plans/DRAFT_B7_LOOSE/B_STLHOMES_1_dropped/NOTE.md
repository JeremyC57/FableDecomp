# Six rows taken out of B_STLHOMES_1 (B7, 2026-12-23)

The drafts are in `files/` (p = new sources, HAND, KIT, table). Each row matched retail in the trial tree. They are out because landed objects outside the kit hold copies that differ from the home.

| Home | Copies that differ | What I know |
|---|---|---|
| 0043027a `clear` of the map<CCharString, long> tree, 41 bytes, size code | 004304e0 004317d0 006768f0 009d4e90, 51 bytes, speed code | Not tried by build. 004304e0 and 004317d0 use the shared fable_map.h and already have FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26 for another instance: a same-shaped opt-in for this instance is the likely cure. 006768f0 has a local STLport model, so it would need the shared header first. 009d4e90 I have not read closely. |
| 00655a2e `list<long>::pop_front`, 22 bytes | 00ac8170, 22 bytes, other bytes | Not tried. 00ac8170 has a local STLport model; the shared list with `erase` out of line (as in files/p/00655a2e.cpp) is the first thing to try. |
| 004da6c8 `~CHitLocation`, 47 bytes, size code | 00816ac0, 53 bytes; 00818180 and 008181e0, 20 bytes | 00816ac0: `#pragma optimize("s", on)` at the end of the file keeps the row but the copy stays at 53 bytes, and six other copies become different. 00818180 and 008181e0 have a local model whose CDefPointer destructor is declared only, so the copy calls it; not tried further. |

004dd7ea (deleting destructor), 004e1c5c (`__destroy_aux`) and 00818ca0 depend on 004da6c8: they call it or emit a copy of it.
