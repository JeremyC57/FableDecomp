import os,subprocess
W=os.environ['W'];L=os.environ['L']
f=subprocess.check_output(['git','-C',W,'ls-files','rebuild/src/compiled/*_009a1090.cpp'],text=True).strip(); s=open(W+'/'+f,newline='').read()
i=s.index('void __cdecl operator delete(void* block);'); j=s.index('struct SStreamingGlyphCacheEntry_013bda70'); k=s.index('class CStreamingFontBank : public CFontBank {'); e=s.index('};\n',k)+3
a=s.index('// Layout: engine/CStreamingFontBank.h, CFontBank.h and CTexture.h'); b=s.index('\n',s.index('functions), so the three classes',a))+1
h='''#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_BASE
#define FABLE_RETAIL_CFONTBANK_DTOR_INLINE
#define FABLE_RETAIL_CSTREAMINGFONTBANK
#include "engine/CStreamingFontBank.h"
#include "engine/CTexture.h"
void __cdecl operator delete(void* block);       // 0x00BFE9BC
void __cdecl operator delete[](void* block);     // 0x00BFEB1C
'''
s=s[:a]+"// Layout: the shared engine/CStreamingFontBank.h, CFontBank.h and CTexture.h. The empty ~CFontBank stands in the class\n//   (FABLE_RETAIL_CFONTBANK_DTOR_INLINE); this unit also emits it as 0x009A0B00, whose row includes this file.\n"+s[b:i]+h+s[j:k]+s[e:]
open(L+'/v7/009a1090.cpp','w',newline='').write(s)
