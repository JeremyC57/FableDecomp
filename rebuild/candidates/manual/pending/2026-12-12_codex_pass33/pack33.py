#!/usr/bin/env python3
"""Codex pass 33 package (2026-12-12): every function that does not land as genuine byte-matching C++ after the C32X landings.
Writes ROWS.tsv here (one line per row: why it is not landed, what to change, how Codex finds it). Run from the repo root:
  python3 rebuild/candidates/manual/pending/2026-12-12_codex_pass33/pack33.py
Inputs: the pass 32 return (ROWS.tsv, c32x/STATUS.tsv, c32x/HELD.tsv, c32x/UNITS.tsv), the landed tree (rebuild/src/compiled), and the
TAILS / BAKED lists below (from tools/landed_metrics.py on 2026-12-12: 58,660 known, 58,541 genuine, 119 not; plus 7 open T1B rows with no
manifest line). No retail bytes are read or written."""
import glob, os, re, collections
HERE = os.path.dirname(os.path.abspath(__file__))
P = "rebuild/candidates/manual/pending/2026-12-11_codex_pass32_return"
tsv = lambda p: [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()]
rows32 = {r[0][2:].lower(): r for r in tsv(f"{P}/ROWS.tsv")[1:]}
st = {r[0]: r for r in tsv(f"{P}/c32x/STATUS.tsv")[1:]}; sth = tsv(f"{P}/c32x/STATUS.tsv")[0]
held = {r[0]: r for r in tsv(f"{P}/c32x/HELD.tsv")[1:]}
src = {}
for p in glob.glob("rebuild/src/compiled/**/*.cpp", recursive=True):
    m = re.search(r"_([0-9a-f]{8})\.cpp$", p)
    if m: src[m.group(1)] = p
# 12 starts found while landing pass 32 (a Codex row's true extent ended before the catalog's next start): never drafted.
TAILS = {"006a6840": (49, "c32x_b1n", "code after 0x006A64D0"), "006bb4a0": (265, "c32v_r5", "tail of 0x006BB1F0's old catalog interval"),
         "007c84f0": (18, "c32x_s1n", "STLport find-forwarder shape, unreferenced"), "007ff460": (6, "c32x_r1", "code after the r1 row"),
         "00825f10": (14, "c32x_b1n", "code after 0x00825E00"), "00871cb0": (11, "c32w_c2", "code after 0x00871A80"),
         "00985d50": (309, "c32x_r1", "code after the r1 row"), "00986b10": (13, "c32x_r1", "code after the r1 row"),
         "0099e750": (152, "c32v_r5", "tail of GFCharStringToFloat's old catalog interval"), "00a36d70": (128, "c32w_c1", "code after 0x00A36A80"),
         "00a69180": (855, "c32w_c2", "code after 0x00A68DE0"), "00a86b10": (28, "c32x_a868c0", "next function after 0x00A868C0 (ret 14h)")}
BAKED = ("00c16580", "00c22a00")
OVERRIDE = {"004a1cb0": "Landing your text as returned (a) splits landed 0x00AEB990 (self ?PreparePrimitives@CParticleEmitterManager@NParticleEngine@@QAEXABUCEnginePrimitivePrepareInfo@2@@Z: "
    "agree_unverified -> split_fixable, your row spells that callee differently) and (b) LNK2005s against landed 0x0049D000 (??0CEnginePrimitiveWeatherMask@@..., "
    "both objects define it strong). C32X's unit REWORK:00aeb990, in order: 0x00AEB2D0 FindVisible (landed self ?FindVisible@CParticleEmitterList@NParticleEngine@@QAEXAAUCEmitterList@2@JABVCEnginePrimitivePrepareInfo@@@Z, "
    "while reloc_bindings also binds a std::list-parameter FindVisible spelling to it; C32X's 0x00AEB990 rework emitted a FindVisible copy that read NEQ 103 v 453 B there, R524-1), "
    "then 0x00AEB990's spelling, then 0x0049D000's copy, then 0x004A1CB0 (whose test must also drop /alternatename)."}   # landed, byte-matching, but the landed source types in a retail address (grade baked_address)
F = lambda s: "".join(f"{k}: {v}. " for k, v in s)
GUIDE = {
 "test_port/LINK_FAIL": ("The row byte-matches but its test does not link under the repo test contract.",
   "Rewrite the test so it links the row's own object and nothing else from the tree: a fixture for every callee under its retail mangled name, no second definition of the row, no definition of a symbol a landed row defines (no LNK2005), and #define FABLE_TEST_LINK_SUBJECT if the test includes the row source.",
   "Compile the test (cl /Od /W3, no /EHsc, -I include) and link it with the row .obj only: each LNK2019 is a missing fixture, each LNK2005 a definition to drop or move inline; check the defines against tree/self_symbols.tsv."),
 "test_port/TCC_FAIL": ("The row byte-matches but its test does not compile under the repo test contract.",
   "Make the test C++03, /Od /W3, no /EHsc, include/ only: no private overlay headers, no sibling-row includes, no try/throw, no C99 or newer constructs.",
   "Compile the test with exactly cl /Od /W3 /nologo -I include against this package's include/ (the HEAD tree, which has none of your pass 32 private overlays) and fix each error."),
 "test_port/alternatename": ("The row's test uses `#pragma comment(linker, \"/alternatename:...\")`, which the repo bans.",
   "Replace each /alternatename with a real fixture definition under the retail mangled name.",
   "grep the test for alternatename; then apply the LINK_FAIL / TCC_FAIL method."),
 "no_test": ("The row byte-matches but has no test.",
   "Write a self-contained behaviour test (C++03, /Od /W3, no /EHsc, include/ only) that links the row object, with a case for every condition in the row and fixtures for its callees.",
   "Cover each branch / call in the row; pin every masked operand (float constants, strings, globals) with an observable check."),
 "SRC_FAIL": ("The row source does not compile in the repo tree (strict headers).",
   "Compile against HEAD's include/ (this package): port any header opt-in you need as an add-only FABLE_RETAIL_* block (hand back an old/new pair), include landed sources by their repo path (../../src/compiled/...), not your pass 32 rows/ path, and use the shared engine header instead of any local model.",
   "Compile the row with its // Flags: line and LANDVERIFY strict headers in mind: cl /c /nologo <flags> -I include <row>.cpp; the first error names the missing header / opt-in / path."),
 "LEAF_MISMATCH": ("The compiled object's function symbol is not the row's leaf.",
   "Make the mangled name of the emitted function equal the row's // Leaf: (class key, cv-qualifiers, calling convention, parameter types) and the PDB / tree spelling.",
   "dumpbin /symbols the row .obj; compare the function symbol with the // Leaf: line and tree/self_symbols.tsv / the PDB names."),
 "DIFFER": ("Under the repo's compile the bytes differ from retail (the grade on record is DIFFER(ours v retail)).",
   "Re-match against HEAD's include/: your pass 32 grade was taken on your own include tree, and some of its changes were not taken (or HEAD moved since).",
   "Compile with this package's include/ and diff against the retail cut (tools/cut_row.py); then continue the matching method from PROBES.md."),
 "RELOC_IDENTITY": ("A relocation in the row maps to the wrong retail target (or one symbol to two targets).",
   "Spell each relocated symbol so it names exactly the retail target the bytes use.",
   "List the row's relocations (dumpbin /relocations) against the retail operands of the cut; every symbol must map to one retail address, the one tree/reloc_bindings.tsv and tree/self_symbols.tsv give."),
 "NOT_GENUINE": ("The row text is not genuine (inline asm, a typed-in retail address or a baked constant).",
   "Remove it: real symbols for addresses; for retail asm follow docs/ASM_RULES.md (intrinsic, else a shared-header helper with a FABLE_PORTABLE twin and a dual-path test).",
   "grep the row for __asm / _emit / naked / 0x00[4-9a-f]..... casts."),
 "asm": ("The row needs retail asm, and the ASM_RULES path is missing (portable twin, dual-path test).",
   "Follow docs/ASM_RULES.md exactly: cite the retail address + instruction, intrinsic first, else an isolated macro-wrapped __asm in a SHARED header with a FABLE_PORTABLE twin and a test that runs both paths.",
   "Your pass 32 C3DBoundingBoxOBBSSE.h (17 __asm) was held for this; restructure it to the rule."),
 "tracker": ("Landing the row as returned would split a landed address: a relocation names a landed function under another spelling than that row's self.",
   "Use the landed spelling for every callee, or, when the landed name is proven wrong, return a RESPELL unit for that landed row (its source, test, bytes SAME) in the same pass.",
   "For each relocation target address, compare your symbol with tree/self_symbols.tsv (last line per address) and tree/reloc_bindings.tsv; the detail column names the split seen."),
 "pk_all": ("An inline / pick-any copy the row object emits differs from retail at the address the binding table gives it (NEQ).",
   "Make the inline body equal retail's copy (header inline text, flags) or stop emitting a copy that retail took from another object.",
   "Run tools/pickany_vs_retail.py on the row object; every copy mapped through tree/reloc_bindings.tsv must be EQ."),
 "strong extra": ("The row object defines other functions non-inline (strong) that other rows own, which collides in the full link (LNK2005).",
   "Declare those functions (or make them header inlines) so the row's object defines only the row.",
   "dumpbin /symbols: every External defined function other than the leaf is the problem."),
 "naming": ("Bytes match but the name is open (several equal candidates).",
   "Settle the name from the PDBs (one PDB set is proof), FSE, strings or callers; else a best-evidence name in retail style registered in DESCRIPTIVE.tsv.",
   "names/answers and the PDB tables of the pass 32 package; the landed callers in this tree."),
 "vtgate2": ("A vftable the row emits does not name retail's functions in every slot (or has fewer slots).",
   "Give the class retail's virtual set: every slot named as retail's function, at least retail's slot count, the retail RTTI class.",
   "Compare the ??_7 your object emits slot by slot with retail's vftable through tree/reloc_bindings.tsv / self_symbols.tsv."),
 "Codex hold": ("Your own pass 32 marked the source as inferred / unproven scope.",
   "Prove the source form (Ego_d locals and lines, FableWin /Od order) or re-author it.",
   "Your pass 32 PROBES.md and STATUS line for the row."),
 "not_matched": ("Hand-authored trial in pass 32; no byte match.", "Match it.", "The full matching method; start from your pass 32 text and PROBES.md."),
 "no_new_split": ("Landing it creates a new split and an LNK2005 (see detail).", "Do the named unit in order.", "See detail."),
 "in-place route": ("A landed FIX row whose landed source no longer matches; the replacement was not packaged in place.",
   "Return the replacement as a FIX for the landed file (same path), with its test and the header opt-ins it needs (add-only).", "Your pass 32 FIX text and the hdr_overlay notes."),
 "TAIL": ("A function start found while landing pass 32 (a row's true extent ended before the catalog's next start). Never drafted; no name.",
   "Find its true extent and author it (name from callers / PDBs / vtables; else descriptive).",
   "Cut it with tools/cut_row.py at the start given (length is the gap to the next start; confirm the real end); look for callers with tools/xref.py."),
 "BAKED": ("Landed and byte-matching, but the landed source types in a retail vftable / data address (grade baked_address).",
   "Replace the typed-in address with the real symbol (a declared vftable / global / import), keep the match, and give it a test that compiles under the contract (your pass 32 test TCC_FAILs).",
   "grep the landed source (tree/landed/) for the address cast; then the TCC_FAIL method for the test."),
}
def guide_key(gate, nxt):
    if gate == "test_port":
        if "alternatename" in nxt: return "test_port/alternatename"
        return "test_port/TCC_FAIL" if "TCC_FAIL" in nxt else "test_port/LINK_FAIL"
    if gate.startswith("LEAF_MISMATCH"): return "LEAF_MISMATCH"
    if gate.startswith("DIFFER"): return "DIFFER"
    if gate.startswith("vtgate2"): return "vtgate2"
    return gate if gate in GUIDE else None
out = [["address", "name", "length", "set", "codex32_grade", "repo_grade", "repo_test", "gate", "reason", "what_to_change", "how_to_find",
        "then", "detail", "codex32_text"]]
for a in sorted(set(rows32) | set(TAILS)):
    if a in TAILS:
        n, b, why = TAILS[a]; g = GUIDE["TAIL"]
        out.append([a, f"FUN_{a}", str(n), "TAIL_NEW", "-", "-", "-", "TAIL", g[0], g[1], g[2], "-", f"found by batch {b}: {why}", "-"]); continue
    fix = rows32.get(a, [""] * 5)[4] == "FIX"   # landed FIX rows: the landed source no longer byte-matches (DIFFER); Codex's replacement is held
    if a in src and a not in BAKED and not fix: continue
    s = dict(zip(sth, st.get(a, [a] + ["-"] * (len(sth) - 1))))
    h = held.get(a)
    gate = h[3] if h else ("no_test" if a == "00701010" else "-"); nxt = h[4] if h else ("S3: the C32X test port was lost; write a test that links the row" if a == "00701010" else "-")
    if a in BAKED: k = "BAKED"
    else: k = guide_key(gate, nxt)
    g = GUIDE.get(k, ("(see detail)", "(see detail)", "(see detail)"))
    then = "-"
    if k and k.startswith(("SRC_FAIL", "LEAF_MISMATCH", "DIFFER")) or (gate in ("SRC_FAIL", "NOT_GENUINE", "RELOC_IDENTITY")):
        m = re.search(r"then the test \(([^)]*)\)", nxt); then = f"then the test ({m.group(1)})" if m else "-"
    if fix: g = (g[0] + " Also: the LANDED source of this FIX row no longer byte-matches (DIFFER at the true extent); your pass 32 text is its replacement.", g[1], g[2])
    detail = " | ".join(x for x in ((h[6] if h else ""), (h[7] if h else ""), s.get("note", "")) if x and x != "-")[:900]
    if a in OVERRIDE: detail = OVERRIDE[a]
    d32 = s.get("row_dir", "-")
    out.append([a, s.get("name", rows32[a][6] if a in rows32 else "-"), s.get("length", "-"), "C32_BAKED" if a in BAKED else ("C32_FIX" if fix else "C32_" + s.get("set", "-")),
                s.get("codex_grade", "-"), s.get("coord_parity", "-"), s.get("coord_test", "-"), gate, g[0], g[1], g[2], then, detail or "-",
                f"codex32/{d32}" if d32 not in ("-", "") else "-"])
open(f"{HERE}/ROWS.tsv", "w").write("\n".join("\t".join(c.replace("\t", " ").replace("\n", " ") for c in r) for r in out) + "\n")
c = collections.Counter(r[7] for r in out[1:]); print(len(out) - 1, "rows"); [print(f"  {v:3} {k}") for k, v in c.most_common()]
