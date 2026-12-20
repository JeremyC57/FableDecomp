import sys
rows=[('00a00920','CGraphicBankStateBlock','0129C888','FableWin.pdb ??_G 0x02D8AD70 + Ego_d ??_E (egod_carved_names.tsv)','FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK','CGraphicBankStateBlock'),
      ('00a5ee70','CStreamingFontBankStateBlock','0129D594','FableWin.pdb ??_G 0x033B2A50 + Ego_d ??_E (egod_carved_names.tsv)','FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK','CStreamingFontBankStateBlock'),
      ('00a61f70','CShaderBankStateBlock','0129D630','FableWin.pdb ??_E 0x0336E910 + Ego_d ??_G (egod_carved_names.tsv)','FABLE_RETAIL_CSHADERBANKSTATEBLOCK','CShaderBankStateBlock'),
      ('00a63320','CFontBankStateBlock','0129DA5C','FableWin.pdb ??_E 0x033B9500 + Ego_d ??_G (egod_carved_names.tsv)','FABLE_RETAIL_CFONTBANKSTATEBLOCK','CFontBankStateBlock'),
      ('00b43b30','CStaticMapBankStateBlock','012A1F3C','FableWin.pdb ??_G 0x02D60150 + Ego_d ??_E (egod_carved_names.tsv)','FABLE_RETAIL_CSTATICMAPBANKSTATEBLOCK_CLASS','CStaticMapBankStateBlock')]
out=sys.argv[1]
for a,c,vt,pdb,opt,hdr in rows:
    up=c.upper()
    pre='#include "engine/CBankStateBlock.h"\n' if c=='CStaticMapBankStateBlock' else ''
    s=f'''// Leaf: ??_G{c}@@UAEPAXI@Z
// {c}::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~{c} and the inline
//   empty ~CBankStateBlock leave only the CBankStateBlock vtable store (0x0129C82C), then operator delete when bit 0 of the flags is set; returns this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x{a.upper()}, 31 bytes.
// Identity (B1, B_BANKSTATEGDEL_1): slot 0 of the {c} vftable 0x{vt} (RTTI .?AV{c}@@ : CBankStateBlock,
//   rebuild/manifest/rtti-vtables-full.tsv; the body fills only that slot). Was ??_GCBankStateBlock@@UAEPAXI@Z, the base class's deleting destructor
//   (its own address is 0x009FCCA0, vtable 0x0129C82C slot 0), a landed name six rows shared (group-1 collision). The class name is the RTTI type descriptor's.
// Name: {pdb}; VC7.1 emits the body as ??_G with ??_E a weak alias (no array new in the unit), so the leaf is the defined ??_G.
// Destructors: FableWin.pdb flags ~{c} compiler-generated (compgen=1) and ~CBankStateBlock user-declared (compgen=0); Ego_r.pdb has
//   no out-of-line ??1 of either, and retail's body stores no {c} vtable, so the derived destructor is implicit and the base's is inline and empty.
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define {opt}
#define FABLE_RETAIL_{up}_IMPLICIT_DTOR
{pre}#include "engine/{hdr}.h"

// VC7.1 emits a class's vtable (and the deleting destructor it names) in every unit that constructs it; this helper is that construction, nothing more
//   (file-local, the LF5_MAKEONE_1 form).
namespace {{
void* MakeOne()
{{
    return new {c};
}}
}}
'''
    open(f'{out}/{a}.cpp','w').write(s)
