# Naming workset of 28 December 2026: 3,607 addresses, the one right name and every edit

Made read-only by 24 research agents, checked by 8 reviewers, ordered by one planner. Tree of the research: 134d30d1f5 to 43422759f4. **Nothing has been compiled: a line here is a finding, not a proof.** Every kit still goes through build, tests, reading and all gate steps.

- `research/BNN.jsonl`: one line per address: right name, evidence, confidence, every edit (file, line, old, new), headers, what has to come first, group. `S1.jsonl`: 67 more, mostly library names whose home and users agree on a wrong form (see below).
- `order/ORDER.md`, `ORDER.tsv`, `KIT_FILES_*.tsv`, `LATER.tsv`: **draft** order for four builders. The owner has decided that wrong copies (functions a compiler wrote into an object with other bytes than Fable.exe has) are researched first; then one order covers both.
- `RESEARCH_BRIEF.md`: facts and rules the agents had. `tools/`: the scripts (paths are those of C's machine).

**Correction to NAMING_AUDIT_2026-12-28:** the audit called a name consistent when home and users agree. 75 addresses with such a name break a library rule all the same (above all owner decision D1: `_Rb_tree::find` and `_M_find` are member templates). `order/STL_SUPPLEMENT.tsv` lists them, `order/STL_RIGHT.tsv` those that are right.

**Settled after the draft order (14:05 UTC, `research/S2.jsonl`, 91 lines, and lines changed in B05 to B20 and S1):** (1) retail's out-of-line `push_back(const T&)` is `std::vector<T>::push_back`, also for callers that hold a `CArray<T>`; 12 names keep the CArray form with low confidence. (2) libpk's area header is the nested class `PKCHandleBasedMemoryPool::CHeader`, the area functions are private. (3) The 8-byte trigger object of libpk is `CEventTriggerRef` in all rows (a descriptive name). The draft order does not hold these lines yet.
