# 00CD325F – std::vector of scripted-thing handles, _M_clear

The old OnReadFinished stub shares the destructor's instruction sequence. The two native entries are distinct. The typed _M_insert_overflow at 00CD36DF calls 00CD325F after constructing the new elements and before installing the new bounds. This is the protected STLport vector::_M_clear member in the shared header, also instantiated with protected access for other base element types. Its original code destroys the occupied range and frees the old allocation. The base owner used the public spelling at its single registered call site. The paired 00CD36DF port repairs the access there.

The compiled instantiation matches 35 bytes and both operands, with no defined vtables or mapped auxiliary functions. The fixture checks old storage release and ordered destruction across empty, reserved and occupied vectors. The linked run selects the production object and the ported range helper.
