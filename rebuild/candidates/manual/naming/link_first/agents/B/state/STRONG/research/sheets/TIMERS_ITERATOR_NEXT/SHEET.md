# TIMERS_ITERATOR_NEXT: pre-increment of the std::map<long, long> iterator

## Names
- 0059299d ??E?$_Rb_tree_iterator@U?$pair@$$CBJJ@std@@U?$_Nonconst_traits@U?$pair@$$CBJJ@std@@@2@@std@@QAEAAU01@XZ. STLport 4.6 _tree.h, by form as landed 005b16ff (the const iterator of the same map) and 00429cea. The only caller, 006e75c0, walks CGameScriptInterface::ScriptTimers, a map<long, long> in Ego_r.pdb.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 0059299d (draft, NOT compiled: /opt/fable_lane/sr/sheets/TIMERS_ITERATOR_NEXT/src/0059299d.cpp): explicit instantiation of the shared header member (recipe of 00429cea); new self.
- 006e75c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/TIMERS_ITERATOR_NEXT/src/006e75c0.cpp): the local iterator takes the STLport names; the walk is unchanged.

## Settled: do not decide again
- 006e75c0 keeps its small local map: only the names change, so the walk keeps its shape.

## Read or inferred
- Read: both rows and two landed siblings.

STATUS: READY
