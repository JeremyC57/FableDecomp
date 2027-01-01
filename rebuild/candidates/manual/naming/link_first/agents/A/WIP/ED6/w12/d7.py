"""w12/d7.py : small rows"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
put('00aeaa90',(''.join(l+'\n' for l in get('00aeaa90').split('\n') if 'the data symbol is unchanged' in l or 'waits on the owner' in l),'//   declaration order); the catalog carries the name. Was the stand-in `void SetCurrentThingManager(void*)`.\n// Data: PMeshDataBank is an Ego_d.pdb public; Ego_r.pdb and FableWin.pdb have NParticleEngine::PMeshDataBank as a file static.\n'),
 ('extern void* g_value_013d2e0c;                     // 0x013D2E0C (read back by GetMeshBank 0x00AEAAB0)\n\nnamespace NParticleEngine {\n','\nnamespace NParticleEngine {\nextern const CMeshDataBank* PMeshDataBank;         // 0x013D2E0C (read back by GetMeshBank 0x00AEAAB0)\n\n'),
 ('    g_value_013d2e0c = (void*)&bank;','    PMeshDataBank = &bank;'))
put('00aeaab0',(''.join(l+'\n' for l in get('00aeaab0').split('\n') if 'the data symbol is unchanged' in l or 'waits on the owner' in l),'//   declaration order); the catalog carries the name. Was the stand-in `long GFGetPreMainMemoryUsed()`.\n// Data: PMeshDataBank is an Ego_d.pdb public; Ego_r.pdb and FableWin.pdb have NParticleEngine::PMeshDataBank as a file static.\n'),
 ('extern "C" const CMeshDataBank* g_GFPreMainMemoryUsed;   // 0x013D2E0C (stored by SetMeshBank 0x00AEAA90); C linkage, symbol unchanged\n\nnamespace NParticleEngine {\n','\nnamespace NParticleEngine {\nextern const CMeshDataBank* PMeshDataBank;   // 0x013D2E0C (stored by SetMeshBank 0x00AEAA90)\n\n'),
 ('*g_GFPreMainMemoryUsed','*PMeshDataBank'))
t=get('009a1090')
def cut(t,a,b):
    i=t.index(a); j=t.index(b,i); return t[:i]+t[j:]
t=cut(t,'struct SStreamingGlyphCacheEntry_013bda70 {','namespace { extern CStreamingFontBank* streamingFontBankList[8]; }')
t=t.replace('extern SStreamingGlyphCacheEntry_013bda70 g_StreamingGlyphCache_013bda70[256][8];          // 0x013BDA70\n','namespace { extern CStreamingGlyphLookup glyphLookup[256][8]; }       // 0x013BDA70: Ego_d.pdb public ?glyphLookup@?A0x..@@3PAY07UCStreamingGlyphLookup@@A, file static in Ego_r.pdb and FableWin.pdb\n')
t=t.replace('SStreamingGlyphCacheEntry_013bda70* entry = &g_StreamingGlyphCache_013bda70[0][0];','CStreamingGlyphLookup* entry = &glyphLookup[0][0];').replace('entry->FontIndex','entry->font').replace('entry->Glyph = 0','entry->ch = 0')
t=t.replace("#define FABLE_RETAIL_CSTREAMINGFONTBANK\n","#define FABLE_RETAIL_CSTREAMINGFONTBANK\n#define FABLE_RETAIL_PASS22_STREAMING_FONT_CTOR\n")
t=t.replace('#include "engine/CStreamingFontBank.h"\n','#include "engine/CStreamingFontBank.h"\n#include "engine/CStreamingGlyphLookup.h"\n')
a=t.index("//   4 bits (cleared together with the second ushort)."); b=t.index('// Shape: the cache walk'); t=t[:a]+'//   4 bits (cleared together with the second ushort): CStreamingGlyphLookup of the PDBs (font:4, cachePos:12, ch), as in GlyphLookup 0x009A1140.\n'+t[b:]
out('009a1090',t)
H=dict(l.split() for l in open(os.environ['S']+'/keep/ED6/anonhash.tsv'))
for a in ('007100a0','0085a9c0','00807b70'):
    t=get(a); i=t.index('// Leaf:'); j=t.index('\n',i); assert '?A0x@' in t[i:j]; out(a,t[:i]+t[i:j].replace('?A0x@','?A0x'+H[a]+'@')+t[j:])
