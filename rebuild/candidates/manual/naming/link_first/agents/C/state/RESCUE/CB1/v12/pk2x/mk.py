import sys,glob,re
P,H=sys.argv[1:]
f=lambda a:open(glob.glob(H+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],newline='').read().replace('\r\n','\n')
open(P+'/inc/libpk/IDataStream.h','w').write('''#ifndef FABLE_LIBPK_IDATASTREAM_H
#define FABLE_LIBPK_IDATASTREAM_H
// The audio library's interface for reading a block of bytes, and its stream over a block of memory. Descriptive names (libpk has no PDB and
// no RTTI). Both destructors are defined in the file of the constructor 0x00C31F60, which writes both class tables.
struct IDataStream {                                         // table 0x012B4E00: 0 pure, 1 the deleting destructor 0x00C31E90
    virtual bool Read(void* dest, unsigned long size) = 0;
    virtual ~IDataStream();                                  // 0x00C31E80
};
struct IRemoteSource;
struct CMemoryStream : IDataStream {                         // table 0x012B4E08: 0 Read, 1 the deleting destructor 0x00C32040
    char*         m_pBuffer;                                 // +0x04
    char*         m_pCursor;                                 // +0x08
    unsigned long m_remaining;                               // +0x0C
    CMemoryStream(IRemoteSource* source);                    // 0x00C31F60
    virtual bool Read(void* dest, unsigned long size);       // 0x00C31EB0
    virtual ~CMemoryStream();                                // 0x00C31F00
};
#endif
''')
K='// Table (kit C_PKTABLES_2): '
def cut(t,a,b): i=t.index(a); j=t.index(b,i); return t[:i]+t[j:]
t=f('00c31f60'); d=f('00c31f00')
t=cut(t,'struct IDataStream {','CMemoryStream::CMemoryStream(IRemoteSource* source)\n'); body=d[re.search(r'^CMemoryStream::~CMemoryStream',d,re.M).start():]
i=t.index('struct IRemoteSource {'); t=t[:i]+K+'the classes come from libpk/IDataStream.h; this file holds both destructors, so that both deleting destructors have retail\'s form.\n#include "libpk/IDataStream.h"\n'+t[i:]
i=re.search(r'^CMemoryStream::CMemoryStream\(',t,re.M).start()
t=t[:i]+'IDataStream::~IDataStream()  // 0x00C31E80\n{\n}\n\n'+t[i:].rstrip('\n')+'\n\n'+body.replace('()\n','()  // 0x00C31F00\n',1)
t=t.replace('// Leaf: ??0CMemoryStream\n','// Leaf: ??0CMemoryStream@@QAE@PAUIRemoteSource@@@Z\n')
open(P+'/src/00c31f60.cpp','w').write(t)
inc='#include "../src/compiled/00/c3/CMemoryStream_CMemoryStream_00c31f60.cpp"\n'; thin='// Thin row: %s in the file of 0x00C31F60, included below; no code of its own.\n'
c=''.join(l+'\n' for l in d.split('\n') if l.startswith('//')); open(P+'/src/00c31f00.cpp','w').write(c+thin%'the destructor is defined'+inc)
for a,s in(('00c31e80','the destructor is defined'),('00c31e90','the deleting destructor is written')):
    x=open(P+'/src/%s.cpp'%a).read(); c=''.join(l+'\n' for l in x.split('\n') if l.startswith('//') and 'Thin row' not in l and 'Flags:' not in l).replace('C_PKTABLES_1','C_PKTABLES_2'); c=re.sub('(// Leaf: .*\n)',r'\1// Flags: /EHsc\n',c,count=1); open(P+'/src/%s.cpp'%a,'w').write(c+thin%s+inc)
open(P+'/src/00c32040.cpp','w').write('''// CMemoryStream::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x00C31F00, then operator delete when bit 0 is set
// Leaf: ??_GCMemoryStream@@UAEPAXI@Z
// Flags: /EHsc
// Naming (kit C_PKTABLES_2, 2026-12-25): the self was ?CLandscapeBackgroundPatch_scalar_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C32040, 30 bytes, slot 1 of the class table 0x012B4E08.
'''+thin%'the deleting destructor is written'+inc)
x=f('00c31eb0'); i=x.index('class CVtable_012b4e08 {'); j=x.index('bool CVtable_012b4e08::Read'); x=x[:i]+x[j:]
x=x.replace('#pragma intrinsic(memcpy)\n','#pragma intrinsic(memcpy)\n#include "libpk/IDataStream.h"\n').replace('bool CVtable_012b4e08::Read','bool CMemoryStream::Read').replace('// Leaf: ?Read@CVtable_012b4e08@@','// Leaf: ?Read@CMemoryStream@@').replace('// CVtable_012b4e08::Read','// CMemoryStream::Read')
x=re.sub(r'(// Leaf: .*\n)',r'\1// Naming (kit C_PKTABLES_2, 2026-12-25): the self was ?Read@CVtable_012b4e08@@UAE_NPAXK@Z.\n',x,count=1); open(P+'/src/00c31eb0.cpp','w').write(x)
x=f('00c17940'); x=cut(x,'struct IDataStream {','struct PKSerialiseCParser {'); x=x.replace('struct PKSerialiseCParser {','#include "libpk/IDataStream.h"\nstruct PKSerialiseCParser {',1); open(P+'/src/00c17940.cpp','w').write(x)
