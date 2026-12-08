# runs/rb (DEF53): 0x0058578B CTCInventory::OpenInventory, the SLONG + State inline-dtor opt-ins (DEF52 od-built, Q52-4)
- Rows (1). T3 nf391 names the row: PULL then RESTORE unchanged (T3_PULL.tsv). Proof: evidence/SYMDIFF.txt, 229 functions SAME HEAD v new,
  only ??_GCActionParamSLONG / ??_GCActionParamState differ; nf391's ??9 / ?_M_incr / ?_M_decr _List_iterator_base and the
  CIntelligentPointer<CThing> iterator copies are identical (pk NEQ in both, the same address).
- Grades RELOCATION_MATCH PASS ns + strict, HEAD and new. pk counts identical (worktree and main-repo bindings); simulated binding 2 NEQ -> EQ,
  0 EQ -> NEQ. relsym 0; ppcheck same; vtgate2 / vtmi BAD -> OK.

- T3: runs/rb/T3_PULL.tsv holds the exact nf391 queue line: pull it before landing and restore it unchanged after (Q52-4).
