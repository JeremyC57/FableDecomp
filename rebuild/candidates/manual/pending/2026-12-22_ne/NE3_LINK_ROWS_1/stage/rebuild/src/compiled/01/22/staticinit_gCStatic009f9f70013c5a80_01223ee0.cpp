// `dynamic initializer for 'GFontTextureCache'' -- nothing to construct at run time; registers the cache's destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01223EE0, oracle length 12 bytes: `push 122A600h ; call 0x004012BC ; pop ecx ; ret`.
// Identity: the first of the two functions of one definition, the font unit's anonymous-namespace CTexture GFontTextureCache at 0x013C5A80 (both PDBs); the second is the
//   atexit destructor 0x0122A600, whose source is included below (Option S). Was the stand-in g_CStatic_009f9f70_013c5a80 (NE3, 2026-12-22, LINK_ROWS_TO_REPAIR.tsv).
#include "../src/compiled/01/22/global_dynamicatexitdestructorforGFontTextureCache_0122a600.cpp"
