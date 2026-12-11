# 00CD319B – std::vector of scripted-thing handles, destructor

The original DisappearFollowers vector type and both debug destruction calls identify this helper. The packet separately marks the old CActiveFile_OnReadFinished spelling PROVEN_LANDED_WRONG. The shared STLport vector destructor instantiation produces the 35-byte body, with __destroy_aux at 00CD2725 and free at 00BFEA14. Its CScriptThing counterpart uses a different size and stride. The base caller at 00CBFB7D already uses this vector destructor. The port also replaces the fabricated Consume_00cd2725 operand at this address.

Both object sizes, operands and self names are in BEFORE_AFTER.tsv and RELOCATIONS.tsv. Neither variant emits a vtable or a mapped auxiliary function. The fixture destroys empty, reserved-empty and occupied vectors and checks every element's destructor and order. The linked run selects the production destructor and uses the real ported range-destruction object.
