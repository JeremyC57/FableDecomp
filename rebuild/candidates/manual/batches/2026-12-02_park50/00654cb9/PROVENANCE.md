# Raw-pointer comparison

FableWin's player_gui_draw_modules.obj retains both overloads of operator==<CThingPhysical const>. The raw-pointer-first overload starts at 0210D8BA. The reverse overload starts at 0210D896. The debug quest-bar DrawAt call at 020EDDA4 reaches the former through thunk 017BBBFF.

In retail the corresponding DrawAt call at 00650066 reaches 00654CB9. The raw base pointer is in ECX and the address of the CIntelligentPointer<const CThingPhysical> is in EDX. The callee invokes CBaseIntelligentPointer::GetPItem on the latter and compares the returned pointer to the former. The reconstructed 21-byte body and its GetPItem relocation at offset 6 match the preceding build. This identifies the original free-template instantiation. The prior CVillageTaskCarryCrate name came from an untyped shared extern-C alias. The correction applies only to this physical address.

The implementation explicitly instantiates the existing CIntelligentPointer.h raw-first comparison. The qualified name retains the top-level const from MSVC's decorated template argument. The checked full-name parser and independent LLVM corpus are recorded with the quest-bar caller.
