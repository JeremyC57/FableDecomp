# CXD_C10_MapTrees_1

Base: 58fd44347beceafa1616e73466253dba8905a429

Six decisions only. All six names passed decisions_check.py --pending against 26 ledger entries. The reservation check for the complete module identified two callers that require coordination. No sources or tables were edited in either chain. No moves are claimed. Please have the owning lanes port each chain together, including every caller and its tests.

## Suit parts

The retail callers 004e0900 and 004e7cc3 bind 004df7ff. CHeroSuitDef.h identifies SuitParts and CTCInventoryClothing.h identifies CurrentClothingSelected as the same map from EClothingSuitPart to long. The old CMember and CSuitPartMap declarations name the same constructor. The latter caller belongs to B and C in SHARED_ROWS.tsv.

| Retail | Member | Evidence |
|---|---|---|
| 004df7ff | map() | FableWin public 0183c610. Uses comparator and allocator temporaries for 004dd12f. |
| 004dd12f | _Rb_tree(compare, allocator) | Calls 004db7be, clears the count and header colour and parent, then links both ends back to the header. |
| 004db7be | _Rb_tree_base(allocator) | Allocates 24 bytes for a tree header with the 8-byte key and value pair. |

The earlier g08 change at 004df7ff split 004dd12f by retaining the surface-initialization symbol at its home. Include the tree and base constructors in the same change. Both outer callers also previously gained one vtable failure. Keep their own vtable definitions stable and compare every vtgate2 diagnostic with HEAD before landing.

## Fire effect containment

CFireEffectCreationSet constructs ContainmentMap at offset 8 in 004e0a05. The TContainmentMap alias in engine/CFireEffectCreationSet.h fixes CDefString, long and CCompareDefString<long>. Caller 004e0a05 is reserved to P3 in PLAN6 batch P3:R2:001.

| Retail | Member | Evidence |
|---|---|---|
| 004df974 | map() | FableWin public 017965a3. Passes two empty policy objects to 004dd446. |
| 004dd446 | _Rb_tree(compare, allocator) | Passes the allocator to 004dbb49, clears the count, colour and parent, and gives the empty tree two self-links. |
| 004dbb49 | _Rb_tree_base(allocator) | Clears the proxy and allocates 24 bytes for the header. |

A VC7.1 type probe on stlport/fable_map.h produced all six decorated spellings in DECISIONS.tsv. The two map constructors have FableWin evidence. Each pair of inner constructor names follows the corresponding specialization in the shared STLport model. The probe establishes the spellings only. No gate, byte comparison or behavioral pass is claimed here.
