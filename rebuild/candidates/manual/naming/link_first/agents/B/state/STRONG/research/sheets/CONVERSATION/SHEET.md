# CONVERSATION (SR4:CONVERSATION and the pushback_iptr groups 006e5790 006c3c30 007aa6b0 008cbb90 008e6940 008f2580)
## Names
- 004ad520 vector<CIntelligentPointer<CThing> >::push_back: FableWin.pdb 0x01B548A0 (one PDB, read); Ego_r types the member vectors of the callers so (read). Self right, pick-any.
- 006e66e0 std::__find<CIntelligentPointer<CThing>*, CThing*>: STLport __find (read); binders 006e6950 006e5790. Self right, pick-any.
- 006e67a0 std::__find<CIntelligentPointer<CThing>*, const CThing*>: STLport __find (read); caller 006e58a0 passes const CThing (PDB signature, read). Self changes.
- 006e66e0 and 006e67a0 have one body: value type CThing* goes to 006e66e0, const CThing* to 006e67a0.
## Rows to edit (all RELOCATION_MATCH on the merged headers)
- 006e67a0: sr/SR4/recipes/home_006e67a0.cpp, explicit instantiation; strong -> pick-any. This clears the hold on the group.
- 006e5790: sr/SR4/recipes/006e5790.cpp (on engine/CScriptConversation.h). Do not take the SR10 recipe of this row.
- 006e58a0: sr/SR4/recipes/006e58a0.cpp; 006e6d30 gets its vector<CConversationLine>::push_back name.
- 006c3c30, 007aa6b0, 008cbb90, 008e6940, 008f2580: sr/SR10/recipes/<addr>.cpp; the local vector stand-in goes, the shared vector and CIntelligentPointer come in. They only refer to 004ad520, no copy.
## Settled
- Strong -> pick-any of 006e67a0 is allowed: the only copy is in 006e58a0 and becomes IDENTICAL. The copies of 006e66e0 and 004ad520 in 006e5790 are IDENTICAL too.
- Differing copies of 004ad520 at HEAD (64 v 82 bytes): 004a3740 (called), 007cdfe0, 007ceb00 (not called). Not touched here; list as HEAD debt.
- The five SR10 rows keep the local classes they have at HEAD and gain none (compared). README: list them, as the push_back ruling asks.
- The other eleven callers of 004ad520 are the group PUSHBACK_IPTR. No order between the two kits.
- All rows are claimed by B.
## Tables and tests
The old reloc_bindings lines of 004ad520 stand in the tables of both CONVERSATION and PUSHBACK_IPTR. A line marked KEEP is still used by the other kit: whichever kit lands second deletes it.
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY
