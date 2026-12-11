# STLport long-vector allocation

The STLport vector<long> assignment at 00454886 passes the element count and a const long range. The typed protected member reproduces all 50 bytes, both physical fields and the returned allocation.

The helper already has a typed landed definition at 0045493E. Both endpoints use const long input and mutable long output with the STLport POD dispatch tag.

BINDINGS.tsv records the superseded spellings. BEFORE_AFTER_OPERANDS.tsv records both original targets. The linked fixture executes 4,096 combinations of allocation size, capacity, assignment and self-assignment.
