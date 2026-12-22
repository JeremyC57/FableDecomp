# LISTFIND_CAMERA: std::__find over list<CIntelligentPointer<CThing> > (home 0069CAF0)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
- Name: the element is CIntelligentPointer<CThing>, not <const CThing>. Both landed callers, RemoveCameraPoint 006984A0 and AddCameraPoint 006991F0, search CGameCameraManager::AvailableCamPoints, and Ego_r.pdb types that member list<CIntelligentPointer<CThing> > (read). The bytes are the same for both elements.
- The third call (0069CF6C) is in the out-of-line `std::find` at 0069CF50, which has no landed row (read).
- 0069CAF0: one typedef and the Leaf line.
- 006984A0 and 006991F0: only the class keys of the local `_List_iterator` and `_Nonconst_traits` change to struct, as STLport has them, so that the bound symbol is the home's (`U`, not `V`). Do not port these two rows to the shared header here: its list find opt-in (FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER) also keeps `find` out of line, and these rows expand it.
- Both callers keep a visible noinline __find body: compare the copies with the home, 60 bytes. The home takes `operator==` through GetPItem on both sides; the callers' text is the same (read).
- vtable name `??_7?$CIntelligentPointer@VCThing@@@@6B@` is not touched.

STATUS: READY TO TRY (compile the 3 rows)
