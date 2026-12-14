# CEAXListener private caller control

This isolated candidate is for review under EXTRA_RULES R3.3. It still
requires one translation unit for the pair. Do not compile a second
00c645d0 or combine it with the existing Option S source. There is one
strong function here, the 96-byte distance setter. The 288-byte private
context caller is a pick-any body from CEAXListener.h. This is an
experiment in ownership. The GameCODA object names establish member
identity. The original inline spelling is unproven.

The caller uses the genuine setter body in the same translation unit.
Making only the setter inline with a private member reference retained
the same two-byte receiver reload as the earlier 290-byte control.
Reversing the roles restores the 288-byte caller. It also works with
inline_depth(0) removed. The private member pointer follows the
explicit-instantiation rule in EXTRA_RULES at line 379. The shared
declaration keeps its private access. INTERNAL.tsv confirms that the
reference lives in a TU-local namespace and the linker discards it.

The exact alternative here uses the combined header set with the
included additive guard. Both bodies equal the previous Option S
bodies with all their symbolic fields. Each row's copy ledger checks its
sibling. The two individual tests passed 750 and 4500 cases using the same
one-strong object. Both production orders passed 2889 family cases each.
SELECTIONS.tsv and PHYSICAL_FIELDS.tsv confirm 2643 bytes and 70 fields
per link, including internal jumps, constants and GUIDs. The tests and
controlled inputs come from the previous joint case. Each test was
recompiled independently. The /opt:ref /opt:noicf links use the six
other existing family objects and omit both prior joint participants.
LNK4078 records the mixed .rdata attributes.

No independent 288-byte caller emerged from these controls. The two
placeholder friend experiments outside this folder were abandoned.
No shared file was changed by them. No candidate here adds a friend.

Use 13.10.3077, /D_USE_ANSI_CPP, the local overlay then the merged
engine and combined header roots. The production object is built
from 00c645d0.cpp with /O2 /Oy /W3. Compile both separate tests with
/Od /W3 and the family test from rows/00c64420/00c64420_test.cpp
with /Od /W3 /DFABLE_TEST_EAX_FAMILY. Input paths containing hdr/
are relative to the pass root. Link the input lists with /incremental:no
/opt:ref /opt:noicf and bufferoverflowu.lib. INPUTS.tsv records hashes.
The alternative is excluded from the standard header merge. No proof
of an original inline definition follows from an exact emission.
