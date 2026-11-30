#!/usr/bin/env python3
"""fix_transferin.py <held_letter_src> <out> <sphere|cylinder>: HP17 item 2 (R502-2, route 'make the copy's body EQ'): the same-TU
noinline CPersistTraits<float>::TransferIn stand-in body (27 B, ParseFloatItem_X) becomes the genuine body of the landed owner
0x0040F7E0 (its statements; spelling and storage unchanged). The models that body needs are added row-locally: three CStringParser
member declarations, EParsedItemType, operator+(const char*, const CCharString&), CSymbolMap::FindSymbol, CPersistContext
(PSymbolMap +4, PersistError), as in the owner's row."""
import sys
src, out, kind = sys.argv[1:4]
t = open(src, encoding='utf-8').read()
# 1. CStringParser: three member declarations (the owner's).
a = '    bool SkipPastNextItemIfIs(const CCharString&);'
assert t.count(a) == 1, 'parser'
i = t.index(a); j = t.index('\n', i)
t = t[:j+1] + ('    CCharString ReadAsString();                                // 0x009BA6F0\n'
               '    EParsedItemType PeekNextItemType();                        // 0x009BA900\n'
               '    float ReadAsFloat();                                       // 0x009BA650\n') + t[j+1:]
# 2. the enum before the parser class.
k = t.index('class CStringParser : public CBaseClass')
t = t[:k] + 'enum EParsedItemType { PARSED_ITEM_SYMBOL = 2 };              // Ego_r / FableWin global enum (enumerator name descriptive; as 0x0040F7E0)\n' + t[k:]
# 3. the stand-in body -> the owner's body, with its models.
if kind == 'sphere':
    old = ('#pragma auto_inline(off)\nfloat ParseFloatItem_X(CPersistContext&, CStringParser&);\n'
           'template<> __declspec(noinline) void CPersistTraits<float>::TransferIn(\n'
           '    CPersistContext& c, CStringParser& p, float* value)\n{ *value = ParseFloatItem_X(c, p); }\n#pragma auto_inline(on)\n')
else:
    old = ('#pragma auto_inline(off)\nfloat ParseFloatItem_X(CPersistContext&, CStringParser&);   // stand-in for the parser/context reads of 0x0040F7E0\n'
           'template<> __declspec(noinline) void CPersistTraits<float>::TransferIn(CPersistContext& c, CStringParser& p, float* value) { *value = ParseFloatItem_X(c, p); }\n'
           '#pragma auto_inline(on)\n')
assert t.count(old) == 1, 'standin'
new = '''// HP17 (2026-11-29, R502-2): the same-TU instantiation now has the genuine body of CPersistTraits<float>::TransferIn (the landed owner
//   0x0040F7E0's statements: a symbol item is looked up in the context's symbol map, a miss reported through PersistError, anything
//   else read as a float), so the copy this TU emits is the retail function (pk EQ at 0x0040F7E0) where the 27-byte stand-in that
//   called ParseFloatItem_X was not. Its spelling and storage are HEAD's. The visible body still tells VC7.1 that `out` is only
//   written through (the frame word the traits temporary shares with the value; a declaration-only member grows the frame by 4).
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690 (hidden result in ecx)
class CSymbolMap { public:
    bool FindSymbol(const CCharString& name, long& value) const;   // 0x009E5170
};
class CPersistContext { public:                                       // Ego_r.pdb, 0x2C bytes (the members 0x0040F7E0 reads)
    void* PDefinitionManager;                                  // +0x00
    const CSymbolMap* PSymbolMap;                              // +0x04
    void PersistError(const CStringParser& parser, const CCharString& message) const; // 0x009BAA90
    const CSymbolMap* PeekPSymbolMap() const { return PSymbolMap; }   // FableWin.pdb ?PeekPSymbolMap@CPersistContext@@QBEPBVCSymbolMap@@XZ (inline; engine/CPersistContext.h)
};
#pragma auto_inline(off)
template<> __declspec(noinline) void CPersistTraits<float>::TransferIn(CPersistContext& context, CStringParser& parser, float* out)
{
    CStringParser& p = parser;
    if (p.PeekNextItemType() == PARSED_ITEM_SYMBOL) {
        CCharString name = p.ReadAsString();
        long value;
        if (!context.PeekPSymbolMap()->FindSymbol(name, value))
            context.PersistError(parser, "Unable to find symbol " + name);
        *out = (float)value;
    }
    else
        *out = p.ReadAsFloat();
}
#pragma auto_inline(on)
'''
t = t.replace(old, new)
open(out, 'w', encoding='utf-8').write(t); print('OK', out)
