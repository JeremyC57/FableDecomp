// CAIStateGroupBase::~CAIStateGroupBase() -- the implicit destructor: destroys Name (CCharString at +0x0C), then chains to the base CBaseClass destructor (tail jump)
// Leaf: ??1CAIStateGroupBase@@UAE@XZ
// Retail: Fable.exe @ 0x008FD288, 19 bytes. Ego_r.pdb and FableWin.pdb type records flag ~CAIStateGroupBase `public virtual compiler-generated`; FableWin.pdb puts it,
//   the base ctor and 214 CAIStateGroup_* ctors / dtors in one object (debug\ai_brain_tables.obj), and Fable.exe has it behind the base ctor 0x008FD255.
// Unit (account C, 2026-12-26): thin row of the base constructor 0x008FD255, whose object holds this function; it was a thin row of 0x008FE862 (ApprenticeHero) before.
#include "../src/compiled/00/8f/CAIStateGroupBase_CAIStateGroupBase_008fd255.cpp"
