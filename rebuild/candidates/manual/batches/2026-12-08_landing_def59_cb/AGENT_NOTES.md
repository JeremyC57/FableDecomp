# Agent DEF59 (2026-12-08): the DEF naming lane after DEF58 (worktree wt_DEF59, HEAD 367b43284f)

## Running count: 3 runs handed back (16 rows: cb 11, cc 2 new, cd 3) + 1 ruling (q_b0082afa0)

## Landing order
1. Ruling Q59-1 (engine/CTCIdleScheduler.h add-only opt-in), then **cb** (11 rows, one batch; header runs/cb/HEADERS/engine/CTCIdleScheduler.h).
2. **cd** (3 self respells; stacked on cb in the tracker run, table lines independent).
3. **cc** (2 new rows: MANIFEST_ROW.tsv first; the jump targets are cb's selves / add lines).
4. Q59-2 (B's 0x0082AFA0 question): runs/q_b0082afa0/README.md; NAME_FIXES.tsv lines wait for it.

## T3_PORT_QUEUE lines answered
One: `nf303 0x004DFA89 port (census) ... entry 715` (STANDIN 1: ??0CIdleWeightMap) is retired by cb (deletes the stand-in line) + cd
(self respell); runs/cd/T3_PULL.tsv has the exact line. No other T3 line's address / unit column names a row of cb / cc / cd. NAME_FIXES_QUEUE lines answered: PRIORITY def59 0x004E3275 + 0x004DD56C / 0x004DD52B / 0x004DBC3A (cb),
0x004DFAC0 (cc), 0x00616580 (+ 0x00B2EB20) (ruling; fixes held), the 0x004DBBED note of `rest of def58` (cb). Open: the CTCInventory
self flips and the rest of def58 (HELD.tsv).

## reloc_bindings lines deleted or respelt (for account B)
- cb: 9 deletes / 10 adds (runs/cb/TABLE_CHANGES.tsv, listed in runs/cb/README.md).
- cd: 1 delete / 2 adds (runs/cd/TABLE_CHANGES.tsv).
- cc: none.

## Learned
- **Q58-1 discriminator answered (cb).** The compiler-generated ~CTCIdleScheduler, forced out of line (x/cb/e4.cpp: overlay
  engine/CTCIdleScheduler.h minus `virtual ~CTCIdleScheduler();`, a qualified `p->CTCIdleScheduler::~CTCIdleScheduler()` call), is
  retail 0x004E3275 exactly: 9 v 9 instructions, no diff (ldiff), no vptr store; relocations ~_Rb_tree<EIdleStateGroup,long> (+0x18),
  ~_Rb_tree<EIdleStateGroup,CAIStateGroupBase*> (+0x0C), jmp ??1CTCBase@@UAE@XZ (runs/cb/evidence/E4_implicit_dtor.txt).
  Both PDBs' type records mark it `public virtual compiler-generated` (Ego_r LF_ONEMETHOD ~CTCIdleScheduler in field list 0x31A38;
  FableWin field list 0x34701); operator= and __vecDelDtor likewise compiler-generated. The leaf stays `??1CTCIdleScheduler@@UAE@XZ`
  (CTCBase's destructor is virtual, so the implicit one is virtual too).
- B's question (0x00616580 / 0x00B2EB20): see RULINGS_NEEDED.tsv / runs README when written. The 71-byte body is the find of any
  signed-4-byte-key tree (dozens of copies in retail).

- cb's emitter is the constructor TU (Ego_r tc_register.obj holds ??0 + vftable + ??_G + ??1 together): the port of 0x004E1537 onto the
  shared header emits all four, so 0x004E3275 / 0x004E3259 are thin rows of it, and its map ctor call pulled in 0x004DFAA7 / 0x004DD542 /
  0x004DBC63. 0x004E3F3F (??_GCIdleSchedulerDef) rebinds 0x004DD52B, so it joins cb.
- The clear rows need FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY explicit `clear` instantiations: the tree-destructor object under
  TREE_CLEAR_OUTOFLINE only declares clear (first try: LEAF_MISMATCH strict, DIFFER 23 v 41).
- The census (cb, cd) shows the landed 0x004E3F21 object emits the whole <EIdle,long> family (map ctor, tree ctor, base ctor, ~map,
  ~_Rb_tree, clear, _M_erase, ??_G), all EQ to retail once bound; that found runs cd and 0x004DFAA2.
- Gap recorded: none repeated >2x. B's second spelling (find<unsigned long>) could not be reproduced (u1 / u2, 220 / 219 v 216 lines);
  it is Q59-2, not a NAME_FIX.
