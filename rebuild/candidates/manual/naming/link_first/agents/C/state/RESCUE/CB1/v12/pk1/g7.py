exec(open(__import__('os').environ['L']+'/v12/pk1/w.py').read())
open(D+'inc/libpk/IDataStream.h','w').write('''#ifndef FABLE_LIBPK_IDATASTREAM_H
#define FABLE_LIBPK_IDATASTREAM_H
// The audio library's interface for reading a block of bytes (class table 0x012B4E00, two slots: 0 pure, 1 the deleting destructor 0x00C31E90).
// Descriptive name (libpk has no PDB and no RTTI), as in the landed CMemoryStream rows 0x00C31F00 and 0x00C31F60.
struct IDataStream {
    virtual bool Read(void* dest, unsigned long size) = 0;   // slot 0
    virtual ~IDataStream() { }                               // slot 1; written inline: this function alone is 0x00C31E80
};
#endif
''')
T='// Table (kit C_PKTABLES_1): 0x012B4E00 has two slots, 0 pure (0x00BFEA08) and 1 the deleting destructor 0x00C31E90; the class comes from libpk/IDataStream.h now.\n'
E='''#include "libpk/IDataStream.h"

namespace {
// Fidelity: scaffolding, not retail: %s
void EmitStreamDestructor(IDataStream* stream)
{
    stream->IDataStream::~IDataStream();
}
}
'''
w('00c31e80','// IDataStream::~IDataStream() -- nothing to release: puts the class table back\n// Leaf: ??1IDataStream@@UAE@XZ\n'+nm('00c31e80')+'// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31E80, 7 bytes. Unwind action of the constructor 0x00C31F60.\n'+T+(E%'this call, not expanded, makes the compiler write the inline destructor as a function.').replace('void EmitStream','#pragma inline_depth(0)\nvoid EmitStream').replace('}\n}\n','}\n#pragma inline_depth()\n}\n'))
w('00c31e90',"// IDataStream::`scalar deleting destructor'(unsigned int) -- the inline empty destructor puts the class table back, then operator delete when bit 0 is set\n// Leaf: ??_GIDataStream@@UAEPAXI@Z\n"+nm('00c31e90')+'// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31E90, 31 bytes, slot 1 of the class table.\n'+T+E%'the call of the inline destructor makes the compiler write the class table and this function.')
