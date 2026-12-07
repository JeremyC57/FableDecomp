# runs/bp (DEF52): 0x005A3E47 / 0x005A79E6 (category B), DEF50's held/bp recipe + include-only engine/CThingPlayerCreature.h (Q51-2)

Rows: 0x005A3E47 0x005A79E6 (CTCInventoryTrade::ConstructBuyActionsList / ...PC). No tracker move, no table line, no relabel. Leaves unchanged.

## What changes
- DEF50's recipe: the file-wide `optimize("y", off)` is scoped to the row function (`y off` before it, `y on` after), and the TU defines
  FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR. The TU's pick-any copies build frame-pointer-omitted as retail's.
- The local empty stand-in `class CThingPlayerCreature : public CThing { };` is replaced by `#include "engine/CThingPlayerCreature.h"` (BEH-lane
  header, not edited; Q51-2) with the five macros its retail branch needs, as the landed includers (e.g. 0x0083CA90) define them:
  FABLE_RETAIL_CINTELLIGENTPOINTER, _CTHINGPHYSICAL, _CTHINGGAMEOBJECT, _CTHINGCREATUREBASE, _CTHINGPLAYERCREATURE.

## Gates (evidence/)
- Grades: 2/2 RELOCATION_MATCH PASS non-strict AND strict (strict headers + strict leaf). HEAD was HEADER_POLICY under strict (local
  CThingPlayerCreature): the run removes the policy failure.
- relsym 0 problems; ppcheck 2/2 same; no header change.
- pk_all v HEAD: per object 5 EQ / 10 NEQ -> 11 EQ / 4 NEQ, 0 EQ -> NEQ. Gains: _List_iterator_base ctor, placement new, _Rb_tree_base_iterator
  `==`, list<CActionParam*> insert / _M_create_node, map insert. With the four spellings simulated, `??_GCActionParam@NUISystem` and
  `??_GCActionParamULONG@NUISystem` are EQ (frame-pointer at HEAD, symeq d7f26ae05d81 / 892058028589; now b74d9e1c349c).
- vtgate2 / stock vtmi: GATE2 BAD at HEAD (CActionParam / ULONG slots), GATE2 OK new.
- R52-1: 0 LNK2005 both orders (HEAD 0). Tracker (eb + oc + bp stacked): only eb's move. Witness: 3/3.
- Stock land_check pre: screen OK, stops at the claim line; lcrest PASS.
