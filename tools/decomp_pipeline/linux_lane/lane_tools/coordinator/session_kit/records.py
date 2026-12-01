import sys, csv
S, L = sys.argv[1:]
N = "rebuild/candidates/manual/naming/"
def app(p, text):
    s = open(p).read()
    if not s.endswith("\n"): s += "\n"
    open(p, "w").write(s + text)
fu = {r[0]: r for r in csv.reader(open(S + '/w22/agentNF562/FOLLOWUPS.tsv'), delimiter='\t')}
app(N + "briefs/BRIEF_NF_BATCH.md", """- **NF562 (2026-12-01; coordinator via the advisor), rulings on coordinator checks:**
  - **Checks (pe.py / objects):** 0x00744440 / 0x00744450 read +0x3C / +0x48 exactly as Ego_r's CTCPerceiveThing::GetSoundRadius /
    GetSmellRadius (0x00756EC0 / 0x00756ED0). HEAD's 0x00AA75C0 object puts `?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z` at
    +0x28 of `??_7CChunkedFileChunk@@6B@`, and retail +0x28 is 0x00AA7690: the HAND add is compile-witnessed. 0x00AA7690's 19 retail
    vftable references are inheritance (Ego_r / FableWin define InitNewInstance only on CChunkedFileChunk and CChunkedFileSuperChunk),
    not a fold. 0x007CA160 is a full push_back body in no fold_list line. HEAD's self for 0x0048D400 is the CThingSearchToolsMethods
    stand-in (RN562-6's premise holds).
  - **NF562-1 (RN562-1, 0x00AA7690): accepted** under RHP1-1 / nf88 (out-of-class `inline` of the header-declared virtual plus a
    qualified-call helper in a never-instantiated anonymous derived class; the helper reads NOADDR leaf=n reach=n). HEADER_QUEUE: the
    in-class body opt-in in engine/CChunkedFileChunk.h retires it and three row-local bodies.
  - **NF562-2 (RN562-2): 0x007CA160 lands alone as a narrowing** (3 -> 2; NF557-1).
  - **NF562-3 (RN562-3): 0x004E24BA is not a naming row;** its self is already the std spelling; the stand-in is 0x008A9020's binding.
  - **NF562-4 (RN562-4): fine as is.**
  - **NF562-5 (RN562-5): R527-1 governs; 0x009CBC50 pulled with its six slot adds** (the five targets' selves are stand-ins and the
    bindings are gained by this port, so R495-2 does not apply). **NF561-4 amended:** a PDB-spelled slot pair gets its line only when the
    target's self already is that spelling, or its self respell lands in the same run. The unit (0x009CBC50 + 0x00401670 / 80 / B0 +
    0x0099ABD0) is NF564's; 0x00401690 is NF563's plain respell.
  - **NF562-6 (RN562-6): 0x0048D400 held (NF532-3, the 0x0056E2F0 case).** Making the GetAllThings spelling a self while the landed
    binder 0x00501450 emits a NEQ pick-any copy of it lets a link pick the wrong body; port the NEQ emitter first (F562-9, NF564).
    0x008A7F60 (its own unit) lands with its callee line under HP31-2; its GetAllWithTC delete stays; the PeekAllThings rewitness went
    with 0x0048D400.
  - **NF562-7 (RN562-7):** (a) is moot with 0x009CBC50 pulled; (b) accepted on NF558-3 (template-label text for the same function).
  - **NF562-8 (RN562-8): yes for the reissue.** The header's one-argument TransferVector spelling may bind 0x004720C3 as a registered
    best guess (DESCRIPTIVE line), after a body comparison with sibling 0x00466A47 and with the target's self respelled in the same unit.
  - **Coordinator slip (relabels):** relabel.tsv's third column is the bare method name and the second the full class (as functions.tsv
    stores them); NF561's four relabels used qualified names and produced doubled prefixes in auto-re-candidates.tsv. This landing's
    relabel.tsv repairs them.
""")
app("rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv", "\n".join([
    "009cbc50 00401670 00401680 004016b0 0099abd0\tNF562 pulled at landing (NF562-5)\t0x009CBC50's vftable slot lines target stand-in selves (R527-1)\tNF564 unit: the four target self respells land with the slot lines (0x00401690 is NF563's)\tNF562-5 / NF561-4 amended",
    "0048d400\tNF562 pulled at landing (NF562-6)\tthe landed binder 0x00501450 emits a NEQ pick-any GetAllThings copy of the spelling the row would make its self (NF532-3)\tNF564 unit with 0x00501450's define-set fix (F562-9)\tNF532-3",
    "00bd27f0\tNF562 held (F562-7)\tsix forms tried (drafts/00bd27f0_d0..d6): each emits the vector<long>::push_back copy NEQ at 0x00485FF3 or breaks the leaf\tsee F562-7 (header-lane / design item)\tNF559-1",
    "0067cdb0 004720c3\tNF562 held (RN562-8)\tits one callee has no PDB name\tNF564 unit: best-guess header spelling with a DESCRIPTIVE line (NF562-8)\tNF562-8",
    "008a9020\tNF562 held (F562-11)\tthe CArray<CDefIndex> form differs from retail (17 of 67 instructions)\tNF564 pool (further forms)\tR521-2",
    "bin: 5 rows\tNF562 header_lane\t0x007712F0 (F562-1), 0x009E4AD0 (F562-2), 0x009D5440 (F562-3), 0x00A5B260 (F562-4), 0x0096A7A0 (F562-5)\tHEADER_QUEUE F562-1..5 (HP33)\t-",
]) + "\n")
hq = []
for k in ('F562-1', 'F562-2', 'F562-3', 'F562-4', 'F562-5'):
    r = fu[k]; hq.append('\t'.join([k, r[1], r[3], 'NF562 FOLLOWUPS (pending/2026-12-01_nf562_handback/FOLLOWUPS.tsv)', 'open']))
hq.append('\t'.join(['NF562-1', '00aa7690 00aa5a60 00ac4fe0 00abc8e0', 'engine/CChunkedFileChunk.h: in-class body opt-in `virtual CChunkedFileChunk* InitNewInstance(CChunkedFileChunk* chunk) const { return chunk; }`; retires 0x00AA7690\'s nf88 helper and the three row-local bodies', 'NF562 RN562-1', 'open']))
app(N + "HEADER_QUEUE.tsv", "\n".join(hq) + "\n")
app("docs/pipeline/GOTCHAS.md", "- (nf562 landing, 2026-12-01) relabel.tsv is address, module (the full class, e.g. `NUISystem::CHoverable`), leaf name (bare, e.g. `Initialise`): relabel_tab writes functions.tsv name / module as given and auto-re-candidates as module::name, so a qualified third column doubles the prefix.\n")
print("ok")
