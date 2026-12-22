# FIND_SHAPE: CTCShapeManager's constructor and destructor on the shared STLport headers
Nothing was compiled. 3 rows edited, two homes (007640F0, 00765210) and the static 013BAD80.
- 007640F0 is `std::__find<CTCShapeManager**,CTCShapeManager*>`: same body as the landed 0050E540, called by the destructor's std::remove; the binder already has this name. Self `Find_007640f0` goes.
- 00765210 `vector<CTCShapeManager*>::_M_insert_overflow` is right; its only binder is the constructor 00762090.
- 013BAD80 `g_ShapeManagers` is the private static CTCShapeManager::RegisteredInstantiations (Ego_d exact; Ego_r initializer).
## Who does the rename of the static
- ATEXIT_4 adds the header opt-in FABLE_RETAIL_CTCSHAPEMANAGER_REGISTEREDINSTANTIATIONS and defines the static (0121EE20, 01229AB0).
- THIS sheet renames it in the two functions that use it (00762090, 00762110). No other landed row uses the old name.
- VECOVF_PTR does not touch it. Order: ATEXIT_4 first; if this kit goes first it carries the same opt-in text.
## Edits
- 007640F0: one-line instantiation (rows.tsv).
- 00762090: vector from stlport/fable_containers.h with VECTOR_OVERFLOW_OUTOFLINE; the row notes say the tag and the `this` temporary share the argument slot only with a visible body.
- 00762110: delete the local std block; `RegisteredInstantiations.erase(std::remove(begin, end, this))`, FIND_NOINLINE_BODY + FIND_RANDOM_DISPATCH. 00764C40 __destroy_aux is called: DESTROY_AUX_FASTCALL_DECL.
## Decisions
- The local classes may stay for CTCBase and the members; then the static is a private member of the local class. The engine header (DRAWSHAPES opt-in for the typed vector) is the better target if the bytes hold.
- std::remove must be the 4.6 text (find, then remove_copy from ++next): if fable_algorithm.h has no such body, keep the local remove / remove_copy over the shared find.

STATUS: READY TO TRY (compile 007640F0, 00762090 = 124 bytes, 00762110 = 174 bytes)
