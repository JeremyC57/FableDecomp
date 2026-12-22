# DEFSTRING_EQ: CDefString::operator== 004B7980 and CDefStringTable::GetString 009D49B0: last wrong callers
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 004b7980 public: bool __thiscall CDefString::operator==(class CCharString const &) const. Self right (both PDBs); ten callers bind it.
- 009d49b0 public: class CCharString __thiscall CDefStringTable::GetString(long) const. Self right (both PDBs).
## Rows to edit (2; symbols, drafts and opt-ins: rows.tsv)
- 005dcf70: move the row's string, string table and def string classes out of the namespace NErase005dcf70 to global scope as class CCharString / CDefStringTable / CDefString (GetString const, long index; operator== const); best by taking fable_string.h and engine/CDefString.h (FABLE_RETAIL_CDEFSTRINGTABLE) and the global GDefStringTable. The visible bodies of the two homes must go or be equal to them
- 006a7c00: real function: CThingFilter_HasInstantiationName::operator()(const CThing&) const (both PDBs; bound so by landed 007a9580). Form of the neighbour 006a7be0 (draft in src/)
## Header edits
- none
## Settled, do not decide again
- 005dcf70: no caller in retail and no name found (Manager::RemoveMatching is the row's own). Leave the self; the element is CAnimationEntry (its __copy 005E18B0 is vector<pair<unsigned long, CAnimationEntry> >, sheet ANIMENTRY), so take that edit into the same kit.
## Read or inferred, other groups
- The CCharString functions the row binds under NErase005dcf70 (0099EC30, 0099EAE0) are settled by the same edit.
- No draft for 005dcf70: the change is wide although mechanical.

STATUS: READY TO TRY (compile 2 rows; 006a7c00 first, it is independent)
