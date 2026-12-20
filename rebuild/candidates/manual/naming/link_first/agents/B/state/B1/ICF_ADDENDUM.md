# ICF addendum for the B_RTREEDTOR kits (B1, answer to A's R-B1-2 question, log line 2621)

Question: retail folds identical bodies (/OPT:ICF), so what kept each byte-identical ~_Rb_tree / container-destructor pair at two addresses?

## Answer: retail was linked without identical-COMDAT folding, so nothing had to keep them apart

1. **No folding anywhere in Fable.exe (decisive, reloc-free bodies).** Reloc-free functions are what ICF folds first, because only
   their bytes are compared. Fable.exe's .text holds 754 separate 16-byte-aligned functions whose whole body is `32 C0 C3`
   (`xor al,al ; ret`), 563 that are `B0 01 C3` (`mov al,1 ; ret`), 139 that are `33 C0 C3` (`xor eax,eax ; ret`) and 730 that start
   `C2 04 00` (`ret 4`). A count of int3-preceded starts on a 16-byte boundary in the first section, run from the retail bytes.
   B_LIST's own `?Get@T@@QAE_NXZ` family shows the same thing: 16 of its 20 rows are `32 C0 C3` at 16 different addresses, with
   no relocations. Under /OPT:ICF each group would be one address.
2. **The link was a /DEBUG link, which makes the VC7.1 linker default to /OPT:NOREF,NOICF.** Fable.exe has linker version 7.10 and
   a CodeView RSDS debug-directory entry naming `C:\Dev\BBBProjects\Fable1_5Release\Fable\Build\Fable.pdb`. With /DEBUG, link.exe
   7.1 defaults /OPT to NOREF and NOICF unless they are given explicitly. The NOREF half can be checked independently: 316 of B1's
   458 group-1 rows, and all 30 RTREEDTOR addresses, have no E8/E9 caller and no absolute dword reference in the image, yet
   they are linked. An /OPT:REF link would have discarded them. Retail behaves like a default /DEBUG link: unreferenced COMDATs
   kept and identical COMDATs not folded.
3. **The repo already relies on this.** EXTRA_RULES.md ("Byte-identical bodies at two addresses are two functions (retail has no
   identical-code folding)"). The full link probe also links with /OPT:NOREF /OPT:NOICF to reproduce the image
   (docs/journal/2026-12/2026-12-18_full_link_probe.md). The apparent folds cited elsewhere are naming disagreements, not folding.
   0x00A44930: the row says vector<CASuspendableProcess*>::empty, while its one caller 0x00A44880 binds
   vector<CSuspendableProcessMicrothread*>::empty at the same address. 0x004DD2B1 ("folded with the other POD-pair tree
   destructors"): reloc_bindings has only one spelling there, the same map<long,long> tree's.
4. **Ruled out for every pair (so no other mechanism is needed):**
   - neither address is referenced at all (no E8/E9 and no absolute dword, so it is in no vtable, atexit list, EH/unwind table or
     function-pointer table: refs.tsv / dref.py over the whole image);
   - both bodies are byte-identical over their full 66 bytes, including the absolute targets of both calls (the tree's _M_erase and
     free 0x00BFEA14). These are exactly the COMDATs /OPT:ICF would merge if it were on.

## Per pair (retail bytes, rel32 calls resolved to absolute targets; `refs` = E8/E9 callers / absolute dword references)

| Kit | Tree dtor | Container dtor | Bytes | Call targets (both) | refs (both) | Status |
|---|---|---|---|---|---|---|
| B_RTREEDTOR_1 | 0x00B44290 | 0x00B44320 | 66 = 66, identical | 0x00B441F0, 0x00BFEA14 | 0/0, 0/0 | committed f40a1ffecd |
| B_RTREEDTOR_2 | 0x009AB700 | 0x009AC200 | 66 = 66, identical | 0x009AA7C0, 0x00BFEA14 | 0/0, 0/0 | held (orphan 0x009A7B70) |
| B_RTREEDTOR_3 | 0x009EF430 | 0x009EF8B0 | 66 = 66, identical | 0x009EECC0, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_4 | 0x00AD2F60 | 0x00AD39A0 | 66 = 66, identical | 0x00AD14E0, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_5 | 0x009EFF10 | 0x009EFFA0 | 66 = 66, identical | 0x009EF6E0, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_6 | 0x00A2CC20 | 0x00A2D290 | 66 = 66, identical | 0x00A2B9D0, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_7 | 0x00BCE550 | 0x00BCE5E0 | 66 = 66, identical | 0x00BCE4B0, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_8 | 0x009F1130 | 0x009F1400 | 66 = 66, identical | 0x009F0D40, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_9 | 0x009C2630 | 0x009C2B40 | 66 = 66, identical | 0x009C1DC0, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_10 | 0x00B2F1F0 | 0x00B2F520 | 66 = 66, identical | 0x00B2EF20, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_11 | 0x00B96B60 | 0x00B97170 | 66 = 66, identical | 0x00B95EE0, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_12 | 0x00AD6810 | 0x00AD7300 | 66 = 66, identical | 0x00AD5240, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_13 | 0x00AD4F30 | 0x00AD5E00 | 66 = 66, identical | 0x00AD3300, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_14 | 0x00A54950 | 0x00A54E50 | 66 = 66, identical | 0x00A54240, 0x00BFEA14 | 0/0, 0/0 | GATES_PASS, handed back |
| B_RTREEDTOR_15 | 0x00AD5F00 | 0x00AD6650 | 66 = 66, identical | 0x00AD3FB0, 0x00BFEA14 | 0/0, 0/0 | gating |

(B_RTREEDTOR_9's first-`C3` scan stopped early on a `C3` operand byte; a fixed 66-byte compare with both calls resolved gives
identical bytes and the targets 0x009C1DC0 / 0x00BFEA14.)

## Consequence for the order question
Folding gives no evidence either way: with NOICF every instantiation the compiler emitted keeps its own address. The pair is
STLport's out-of-line ~_Rb_tree COMDAT and the container's out-of-line destructor COMDAT (the container holds the tree as `_M_t`
and inlines its whole destructor). Which address is which still rests on the R-B1-2 checks recorded in each kit: the container
destructor directly follows the container's constructor. The names stay descriptive (descriptive_names.tsv), as approved.
