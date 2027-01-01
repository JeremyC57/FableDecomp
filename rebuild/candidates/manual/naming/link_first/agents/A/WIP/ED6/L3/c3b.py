"""c3b.py : 0x00C3D090 by its SDK name, from the inline body of engine/CCodaContext.h -> w/c3b"""
import os
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/c3b/'"))
t='''// CCodaContext::SetError(int error) -- keep the first error of the sound library in CODA_Error and hand it to the error callback
// Leaf: ?SetError@CCodaContext@@QAEXH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3D090, 35 bytes, thiscall, `ret 4`.
// Name: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj (one source): every caller passes CODA 0x0143BB58 and an error number.
// Pick-any: an ordinary function in retail, expanded behind its definition in the same source file (0x00C3DA00 to 0x00C3DFD0). Its body stands in
// engine/CCodaContext.h for those rows, so this row writes the same form; it is strong again when the rows of its file are one unit.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCodaContext.h"

namespace {   // Fidelity: scaffolding, not retail: takes the address, so that the compiler writes the function.
typedef void (CCodaContext::*TSetError)(int);
TSetError AddressOfSetError() { return &CCodaContext::SetError; }
}
'''
wr(rd('00c3d090')[0],t); open(D+'rows','w').write('00c3d090\n')
