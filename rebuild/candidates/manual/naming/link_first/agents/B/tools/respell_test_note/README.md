# respell_batch.py: a test's gained header warning is a note

`respell_batch.py build` takes a row back when its test gains a SHARED_HEADER_AVAILABLE warning. The gate does not: `kit/hdr_gate.py` stops on row
sources and prints a test's gained warning as a note, because a test may model a class to look at a private member. The patch makes the builder do the
same and print `test note: ...`. Row sources stay strict.

First case: five tests of kit B_VECCLEAR_3. Patch against FullDecomp fca79e293d (`patch -p1`). B's coordinator checked that it applies. No unit test comes with it.
