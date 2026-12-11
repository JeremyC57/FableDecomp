# Unguarded targeting sort caller

The archived source used two ordinary functions for two STLport templates. The existing caller at 007FA610 instantiates __unguarded_insertion_sort_aux and the owner at 007FA0E0 instantiates __unguarded_linear_insert. The rebuilt source agrees with both, emits the same 130-byte loop and relocates the loop call to the 116-byte existing owner. PDB type arguments and the native stack convention are documented with the assigned 007FA230 row.
