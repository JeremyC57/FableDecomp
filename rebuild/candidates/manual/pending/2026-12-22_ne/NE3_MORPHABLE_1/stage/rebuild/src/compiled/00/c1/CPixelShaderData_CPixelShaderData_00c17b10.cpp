// PKCTRMorphable::~PKCTRMorphable() -- deletes the container it holds at +4 (a tree or an array) through the interface's virtual destructor
// Leaf: ??1PKCTRMorphable@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C17B10, 86 bytes. Slot 14 of the table 0x012B2DEC reaches it through 0x00C18A20.
// Identity: descriptive, libpk has no PDB or RTTI. The table 0x012B2DEC is that of libpk/PKCTRMorphable.h, whose other 14 slots are landed; its functions log as
//   ".\\PKCTRMorphable.cpp", and libpk names its classes after their files.
// Naming (kit NE3_MORPHABLE_1, 2026-12-23): it stood as ??1CPixelShaderData@@QAE@XZ, a propagated label. CPixelShaderData is a class of the engine with its own table 0x0129D58C
//   (RTTI) and its own destructor 0x00A5EC10.
// Shape: the interface's empty inline destructor stores its table 0x012B2DB0 at the end; EH state 0 covers the body and its funclet 0x01211F10 calls that destructor's copy.
// TU: the unit also emits, pick-any, 0x00C17AD0, 0x00C17AF0 and 0x00C18A20; those three rows are Option S thin rows of this one.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT
#include "libpk/PKCTRMorphable.h"

PKCTRMorphable::~PKCTRMorphable()
{
    if (Implementation) {
        delete Implementation;
        Implementation = 0;
    }
}
