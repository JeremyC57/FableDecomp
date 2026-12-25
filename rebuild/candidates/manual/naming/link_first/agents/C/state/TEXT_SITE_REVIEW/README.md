# Review: may leafeq.py accept one text constant that becomes a named variable at one place?

Asked for by the owner on 2026-12-25; done by a separate agent of account C with the sources, without C's recommendation. C checked the facts, the prototype and its cases again. This is material for the owner's answer, not the answer.

**Result: yes, but only for a text constant that becomes a named variable with a landed address, one listed place at a time. A move from one text constant to another stays refused.**

C's question (2026-12-25 01:19) was wrong on one point: the second empty text is no text constant. It is the variable `CCharString::NullChar`.

## Facts
- 0x008D7C20 pushes 0x0122D70E (field at +0x11) and loads 0x0129AAF4 after a null test (field at +0x4C). Both hold a zero byte. 0x0122D70E is pushed as an argument 3,717 times in .text, 0x0129AAF4 never (611 uses).
- Ego_r.exe has the same constructor: it pushes `??_C@_00CNPNBAHC@?$AA@`, and the inline GetCRC loads `?NullChar@CCharString@@1DB`. All three PDBs have that name, and so does NAMES.tsv for 0x0129AAF4.
- The new text (`Filter("")` with the shared GetCRC) is the source, not a trick; HEAD's own `data = ""` is the error. EXTRA_RULES of 2026-11-20 (relocation targets) says the same.

## Why the present rules do not suffice
No map line fails at +0x4C, a row-wide line at +0x11. An offset line stops at the assert for `__real@`. `--data-addend` fails because the addresses differ. LEAFEQ_SITE.tsv is for exception funclets, NUMBER_SYMBOL.tsv for typed-in numbers.

## Conditions, all needed for each line of a separate file TEXT_SITE.tsv (address, offset, head_text, new_symbol)
1. HEAD has one DIR32 there to exactly that `??_C@` constant, defined in its own object.
2. The new object has one DIR32 there to new_symbol; both fields are zero.
3. new_symbol is an undefined external of the new object, never `??_C@`, `__real@` or `$...`.
4. It has exactly one address in HEAD's reloc_bindings.tsv and the same one after the kit; a binding that only the kit adds does not count.
5. The four bytes of Fable.exe at row + offset equal that address.
6. NAMES.tsv gives new_symbol as the name of that address.
7. All unlisted places of the same text in the function hold one other address in Fable.exe.
8. One line per place, every line used, never with --eh; the grade is RELOCATION_MATCH before and after; the README cites the PDB. Everything else is compared as today.

Not in column 6 of LEAFEQ.tsv: rename_map of leafeq_eh.py skips lines of three columns only for `__real@` and would read such a line as a row-wide rename.

## Must still be refused (all tried with the prototype)
A line at +0x11; both places; `L""`; a stand-in name (17 spellings are bound to 0x0129AAF4, so condition 4 alone is not enough); no binding; a binding only from the kit; a binding elsewhere, doubled or moved; a stale offset; a double line; an addend; another unmapped change; a text used once.

## Files
- `text_site.py`: the prototype for conditions 1 to 7. `leafeq_change.txt`: how leafeq.py would call it (option --text-site KIT ROW EXE HEAD_BINDINGS NEW_BINDINGS NAMES).
- Not in the prototype: condition 8, and the wiring into land_check.sh. The accept line should be printed only on PASS.

## The one line that is needed
`008d7c20  4c  ??_C@_00CNPNBAHC@?$AA@  ?NullChar@CCharString@@1DB`. The other four rows hold no text; they wait on the constructor.

## Not checked
The full gate, the link and the row's test with this change; how common the case is.
