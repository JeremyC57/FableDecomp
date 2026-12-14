# CIsThingAlive predicate destructor controls

No source proposed. These comparisons preserve the real 004aa840 actor destructor and its name. A plus sign means exact size and all non-field bytes for that body in the stock 3077 compile. The first target is the complete destructor at 00e241b0 (84 bytes). The second is the scalar deleting destructor at 00cdf160 (45). The remaining checks are 00cddb40 (31), 004aa840 (66) and 004ab170 (87).

DECLARATIONS.tsv changes the inline settings at the member declaration rather than the out-of-class body. The 52 compiles also cover in-class, forced and implicit variants. The actor and abstract predicate declaration scopes at depth 1 give the correct 84-byte destructor, the 66-byte actor and 87-byte actor scalar. The 46-byte deleting body references the right 004aa840 at +0xd. It calls CPredicateBase::~CPredicateBase at +0x14 instead of expanding the 012c2ff4 vptr store at +0x18. The 104-byte version expands the actor as well as the base. The earlier direct predicate and base controls are in ../predicate.

BUDGET.tsv gives 56 stock /d2inlT trials for the small isolated owner. At 63 the forced predicate has lengths 25/45, with a 66-byte actor and a short 30-byte deleting actor. At 64 both actor methods are exact and the predicate switches to 84/104. None of the 108 trials meets all five checks. The private helper calls only the proposed destructor leaf under the self-reference rule. No second actor type or out-of-line duplicate was introduced.

Run agent33/predicate63.py and agent33/predicate_cost63.py via ../venv/bin/python from pass33.

## Additional standalone controls

BINARY.tsv tests /Og- with file-level global optimization restored and the VC7.1 budget inliner, including its vol7 to vol8 transition. It goes from a 25/45 predicate and 30-byte actor scalar to 84/104 or 84/46 with the right actor cleanup. JOINT.tsv crosses these controls and the heuristic thresholds with counted pointer member definitions and the abstract base inline setting. BOUND.tsv compares implicit cleanup points and the class definition scopes. It includes 24 compiler rejections where auto_inline was not legal inside a function. Applying a limit inside the actor destructor can obtain 84/63, with a call to the counted destructor after expanding the actor. It leaves the 45-byte target unsatisfied. MIXED.tsv checks size and global optimizer diagnostics. No such per-function controls were adopted.

VIRTUAL.tsv includes the predicate's real virtual siblings, direct construction or implicit copies, and qualified references in multiple orders. AUTO.tsv compares lifetimes of actual local predicates. None of the 84-byte complete implementations produced a 45-byte scalar sibling. The actor declaration by itself gives a 45-byte scalar, but a forced complete body then shrinks to 25. The final paired script owners in ../predicate-real/ use the actor declaration in the Clone unit and never request a complete body. They are valid only in the documented group.

The additional diagnostic scripts are agent33/pred_binary63.py, pred_joint63.py, pred_bound63.py, pred_mixed63.py, pred_virtual63.py and pred_auto63.py. Failed and comparison trials here are evidence, not staging candidates.

## Additional checks of the complete owner

IMPLICIT.tsv, LIMIT.tsv and LATEBASE.tsv retain another 272 trials. Leaving the derived destructor implicit drops the required first vtable store, giving 78 bytes. The ordinary, forced and throw() in-class declarations keep the store. The 80 inline-size trials up to /d2inlS1000 do not separate the nested actor and base expansions. The last 144 trials move the abstract destructor definition out of the class and vary its visibility, normal or forced expansion, recursion, depth and /Ob1. For the 112 exact 84-byte instances the deleting sibling lengths are 30 (16), 46 (48) or 104 (48). The 32 other combinations drop the complete body to 43 and the actor scalar to 46. All are diagnostics only. See agent33/pred_implicit63.py, pred_limits63.py and pred_latebase63.py.
