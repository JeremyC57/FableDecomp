# runs/oe (DEF53): the out-of-line SLONG / State / ULONG ??_G copies left after eb (Q50-2 precondition, od's recipe; PRIORITY def53 line 1)
Rows (3): 0x004804DE (SLONG + ULONG opt-ins), 0x004830A1 (SLONG + State), 0x0058AF10 (SLONG + ULONG). One `#define` per class:
FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27 / _STATE_INLINE_DTOR / _ULONG_INLINE_DTOR (both PDBs: user-declared public virtual dtors).
No header change, no tracker move, no table line, no T3 line. Leaves unchanged.
- Grades: RELOCATION_MATCH PASS non-strict HEAD and new; strict 0x0058AF10 PASS, 0x004804DE / 0x004830A1 HEADER_POLICY at HEAD and new
  alike (row-local CTCFishing, Q51-3 / R57-3 parity: one #define added, local model untouched).
- q2class: every family ??_G copy in the three objects is now the /Os inline body b74d9e1c349c (was fa28863bdc7e / 5b2175036467 /
  b7f49498f57b, out of line). symdiff (evidence/SYMDIFF.txt): only those copies differ; 0x0058AF10's leaf hash changes by $L label
  renumbering alone (graded RELOCATION_MATCH).
- pk_all v HEAD (worktree and main-repo bindings, PK_MAIN.txt): counts identical; simulated binding (PK_BINDING_SIM.txt): 2 NEQ -> EQ per
  object, 0 EQ -> NEQ. Every NEQ copy is also NEQ in HEAD's object, symeq-identical (SYMDIFF SAME).
- relsym 0 problems; ppcheck 3/3 same; vtgate2 + vtmi BAD -> OK on all three.
