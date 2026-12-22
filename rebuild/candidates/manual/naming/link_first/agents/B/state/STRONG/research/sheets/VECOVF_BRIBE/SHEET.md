# VECOVF_BRIBE: copy of a deque range into vector<CCrimeWaitingForBribe> (home 007B4BE0, right at HEAD)
Nothing was compiled. 2 rows edited, 007B51B0 comes from account A. All three spell the vector without its allocator argument, and the deque iterator without its traits.
- 007B4F20 back_insert_iterator<vector<CCrimeWaitingForBribe> >::operator=
- 007B5030 std::__copy(deque iterator, deque iterator, back_insert_iterator, random_access_iterator_tag, int*)
- 007B51B0 std::__copy_aux for the same types. The landed caller 007B52B0 already binds the new name (read). NOT in this kit: account A lands it (kit LF23_TINST_B1B, over `_Deque_iterator<CCrimeWaitingForBribe>`).
## Steps
1. engine/CCrimeWaitingForBribe.h, stlport/fable_deque.h, stlport/fable_containers.h with the opt-ins of rows.tsv; one explicit instantiation per row.
2. 007B4F20 and 007B5030 expand push_back and call 007B4BE0; the overflow copy they emit must equal it, or declare it only.
3. 007B51B0 calls 007B5030. After A's kit has landed, read which spelling of 007B5030 it binds: if it is the new self of rows.tsv, drop the old binding line (tables.tsv says it stays for this caller); if not, use A's spelling here, provided it has the traits and allocator arguments.
- Uncertain: fable_deque.h beside FABLE_RETAIL_STLP_BACK_INSERTER has not been tried in one TU as far as I read.
- Sheet bribe edits 007B42D0, 007B5370, 007B5470, 007B3760: no shared row, any order.

STATUS: WAITS (for account A's kit LF23_TINST_B1B to land 007B51B0); then READY TO TRY (compile 007B4F20 and 007B5030)
