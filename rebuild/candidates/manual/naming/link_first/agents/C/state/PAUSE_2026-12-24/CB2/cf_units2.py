src=open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/cf_units.py').read(); exec(src[:src.index("C='FABLE_RETAIL_CCHUNKEDFILECHUNK'")])
a='00ac4fe0'; h=head(a,D)
h+=['// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC4FE0.',
 '// Copies: the class of the shared header has its constructor and destructor inline, as retail\'s header had: all three PDBs take the class\'s other functions from',
 '//   lib_mirrored_texture_highlights_chunk.obj, but these two from lib_3d_mesh_file.obj. This object holds the destructor 0x00A9D330 and the deleting destructor',
 '//   0x00A9D360 as pick-any COMDATs; those two rows are thin rows of it.'] if not any('Retail:' in x for x in h) else []
open(g(a),'w').write('\n'.join(h)+'''
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CMIRROREDTEXTUREHIGHLIGHTSCHUNK
#include "engine/CMirroredTextureHighlightsChunk.h"

namespace {
// Fidelity: scaffolding, not retail. The compiler sees the destructor's body here before it writes the deleting destructor (slot 0) out, and
// then expands it there, as in retail's 0x00A9D360. File-local, never called.
void DestroyOne(CMirroredTextureHighlightsChunk* p) { p->CMirroredTextureHighlightsChunk::~CMirroredTextureHighlightsChunk(); }
}

CChunkedFileChunk* CMirroredTextureHighlightsChunk::CreateNewInstance() const
{
    return InitNewInstance(new CMirroredTextureHighlightsChunk);
}
''')
def thin2(a,u,t):
    h=head(a,D)+t; open(g(a),'w').write('\n'.join(h)+'\n#include "../%s"\n'%g(u)[len('rebuild/'):])
thin2('00a9d330',a,['// Option S thin row: the class of engine/CMirroredTextureHighlightsChunk.h has this destructor inline. The unit 0x00AC4FE0 emits it as a pick-any COMDAT','//   with retail\'s bytes; it is included below with no code of its own.'])
thin('00a9d360',a,0)
p=g('00a9a7c0'); s=open(p).read()
i=s.index('// TU:'); j=s.index('\n#',i)
print(s[i:j])
s=s[:i]+'''// TU: both PDBs flag the destructor compgen=1, so the class declares none; a file-local helper that nothing calls makes the compiler write it out.
'''.rstrip('\n')+s[j:]
k=s.index('C3DAnimFileBoneMaskChunk::C3DAnimFileBoneMaskChunk()')
s=s[:k]+'''namespace {
// Fidelity: scaffolding, not retail: makes this object hold the implicit destructor. File-local, never called.
void DestroyOne(C3DAnimFileBoneMaskChunk* p) { p->C3DAnimFileBoneMaskChunk::~C3DAnimFileBoneMaskChunk(); }
}
'''
open(p,'w').write(s)
