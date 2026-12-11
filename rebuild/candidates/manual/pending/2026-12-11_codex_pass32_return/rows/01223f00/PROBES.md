# 32-pixel streaming font cache initializer

This row and 01223F60 are compiler-generated entries from lib_streaming_font_bank.obj. FableWin identifies GFontTextureCache, GFontPixelLookupTable and the two anonymous-namespace StreamingFontCacheBufferData_static objects. The 32- and 64-pixel caches are linked in both directions. Offsets within a single cache object refer to members of StreamingFontCacheBufferData. The addresses and COFF addends for each access are listed in crt-operands.tsv.

Compiling just the cache arrays allowed VC7.1 to fold the early stores. Restoring the preceding texture and lookup table in declaration order generates the original four dynamic initializer entries. Their addresses occur once in this order in retail. The two registered destructors also reproduce the native operators and data references. Both cache bodies match individually, 88 bytes at 01223F00 and 93 bytes at 01223F60. No vtables are emitted.

Use one instance of StreamingFontCacheGlobals.cpp for the whole group. The address-specific sources select entries for grading. The four earlier initializer and destructor owners have equivalent selection sources under respell. The reader at 009A25D0 previously referred to two synthetic layout objects. Its proposed source uses the two cache objects and their original width and height members. Three more readers already use the shared cache type.

The fixture checks the two headers, both cache links, both entry array extents, and every one of the 512 small and 128 large glyph records at startup. It passes in both standalone and separately compiled modes.
