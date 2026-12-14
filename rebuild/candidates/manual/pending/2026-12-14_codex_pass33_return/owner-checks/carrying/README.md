# Carrying and screen filter proposals

Hold for joint ownership under the same-class rule in EXTRA_RULES.md.
Compile 006a23e0.cpp once with the opt-in header patch. It supplies
both 006a2220 and 006a23e0. Omit their old objects in a grouped build.
Do not apply this as an individual strong definition replacement.

The previously landed function at 006a23e0 had a private NRemap006a23e0
type family. Its sole registered caller 00705d40 uses the unqualified
CTCCarrying member in FableWin. The debug compiler records both methods
in module 265 without the inline flag. The PDB frame offsets in section 2
are 00a88ee0 for GetAllCarriedThings and 00a898c0 for
ResetAllCarriedThingsAsBypassFilter. The class header already has the
packed carry records, BypassFilters and Key and a const vector-output
declaration. Only the reset declaration is added behind an opt-in.
The other types and accessors come from the existing project headers.

The 311-byte reset body and all 15 relocation sites match the old
object after rebinding. The output vector is populated from carry slots
by the 161-byte getter with three calls. This removes the old private
constructor, accessors and destructor, selects the 01238c6c table,
uses the stock 006a3950 vector insertion and calls the spell effect
interpolator's ScreenFilterSetFlags at 006b83e0. That forwarder passes
the same list and Key to the priority stack at +90h. BINDINGS.tsv lists
all changes. Both methods pass the independent branch relocation check
with no errors or warnings. The 310-byte declaration-only control
reloads the vector storage for deallocation. An inline version also gives
311 bytes but the debug inline flags do not support that solution.

The /Od test driver exercises 8,192 cases including empty, expired,
live, repeated and unbound slots, null keys, growth, receiver, ordering,
bypass flags and cleanup. Its standalone build uses pointer fixtures.
Both additional orders use real pointer and insertion owners and the
interpolator forwarder. GetWorld and the downstream priority stack remain
test boundaries. PHYSICAL.tsv, FIELDS.tsv and SLOTS.tsv record 13 matching
bodies, 52 fields and two slots per order. The linker reports LNK4078
on the read-only data sections in all three builds. The copy checker
found 12 EQ, four ambiguous equal results and 54 without a catalog
address. No NEQ was reported. This does not retire the global aliases
until the grouped replacement is accepted.

Local reproduction uses carrytest63.py, carryproof63.py and carrydoc63.py
in the pass directory. The native test defines FABLE_PASS33_REAL_POINTERS
and links 00a01b10, 00a01b50, 00a01b90, 00a01c10, 006b83e0, 006a3950,
00436ac0, 006a3130 and 006a3180 before and after the subject pair.
