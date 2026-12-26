// `dynamic initializer for 'error'' -- its constructor does nothing; registers the exit destructor 0x01228A50 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121A110, 12 bytes.
// Name: Ego_r.pdb ui_dirtydisc.obj and FableWin.pdb have `dynamic initializer for 'error''; second source: of the statics that Ego_r.pdb has between GConsoleDebugString (0x0121A0F0 here) and DEMO_WORLD_NAME (0x0121A11C, directly behind this function, as 0x0100C52C behind 0x0100C520 there) only `error` has an exit destructor of 1 byte; the others have 60 and 65 (kit E4_STATICS_1).
// CDirtyDiscError has no data and does nothing in the PC game: every member function has 1 byte in Ego_r.pdb. The address of the object is used nowhere.
class CDirtyDiscError {
public:
    CDirtyDiscError() { }
    ~CDirtyDiscError() { }
};

static CDirtyDiscError error;
