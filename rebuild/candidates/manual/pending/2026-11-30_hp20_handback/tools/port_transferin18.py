#!/usr/bin/env python3
"""port_transferin18.py <hp17_row.cpp> <out.cpp>: HP18 item 1. From HP17's unit text (letter respell + row-local EQ copy) to the shared
headers: CPersistContext.h (FABLE_RETAIL_CPERSISTCONTEXT + _PEEKPSYMBOLMAP) and CSymbolMap.h (the new FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS)
replace the local CPersistContext / CSymbolMap models; the copy is spelled as the PDB member (QAE..AAM, float&) and made pick-any
(`template<> inline __declspec(noinline)`); the local enumerator takes CParsedItem.h's name for 2. Asserts every edit applies once."""
import sys, re
src, out = sys.argv[1:3]; t = open(src).read()
def rep(old, new, n=1):
    global t
    c = t.count(old); assert c == n, (old[:60], c); t = t.replace(old, new)
# 1. includes in place of the forward declaration (after the STLport include, as 0x009E81E0 orders them)
rep('class CPersistContext;\n', '')
rep('#include "stlport/fable_containers.h"\n',
    '#include "stlport/fable_containers.h"\n'
    '// HP18 (2026-11-29, RHP17-2): CPersistContext and CSymbolMap from their shared headers (declarations only; the row keeps its local\n'
    '//   CCharString / CStringParser models, whose class names the headers forward-declare).\n'
    '#define FABLE_RETAIL_CPERSISTCONTEXT\n#define FABLE_RETAIL_CPERSISTCONTEXT_PEEKPSYMBOLMAP\n#include "engine/CPersistContext.h"\n'
    '#define FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS\n#include "engine/CSymbolMap.h"\n')
# 2. the local models HP17 added go
m = re.search(r'class CSymbolMap \{ public:\n.*?\n\};\nclass CPersistContext \{ public:.*?\n\};\n', t, re.S); assert m; t = t[:m.start()] + t[m.end():]
# 3. enumerator name (CParsedItem.h: PARSED_ITEM_STRING=2)
rep('enum EParsedItemType { PARSED_ITEM_SYMBOL = 2 };              // Ego_r / FableWin global enum (enumerator name descriptive; as 0x0040F7E0)',
    'enum EParsedItemType { PARSED_ITEM_STRING = 2 };              // Ego_r / FableWin global enum (engine/CParsedItem.h names 2 PARSED_ITEM_STRING)')
rep('== PARSED_ITEM_SYMBOL', '== PARSED_ITEM_STRING')
# 4. the primary template and the copy: float& (QAE..AAM), pick-any
t, n = re.subn(r'(void TransferIn\(CPersistContext&, CStringParser&, )T\*\);', r'\1T&);', t); assert n == 1
rep('template<> __declspec(noinline) void CPersistTraits<float>::TransferIn(CPersistContext& context, CStringParser& parser, float* out)',
    'template<> inline __declspec(noinline) void CPersistTraits<float>::TransferIn(CPersistContext& context, CStringParser& parser, float& value)')
rep('        long value;\n        if (!context.PeekPSymbolMap()->FindSymbol(name, value))', '        long symbolValue;\n        if (!context.PeekPSymbolMap()->FindSymbol(name, symbolValue))')
rep('        *out = (float)value;', '        value = (float)symbolValue;')
rep('        *out = p.ReadAsFloat();', '        value = p.ReadAsFloat();')
k = t.count('TransferIn(context, parser, &value);'); assert k in (1, 2), k
t = t.replace('TransferIn(context, parser, &value);', 'TransferIn(context, parser, value);')
# 5. comment block (HP17 text -> HP18)
m = re.search(r'// HP17 \(2026-11-29, R502-2\): the same-TU instantiation.*?\n(?!//)', t, re.S); assert m
t = t[:m.start()] + ('// HP17 / HP18 (2026-11-29, R502-2 / RHP17-2): the same-TU instantiation carries the genuine body of Ego_r.pdb / FableWin.pdb\n'
 '//   ?TransferIn@?$CPersistTraits@M@@QAEXAAVCPersistContext@@AAVCStringParser@@AAM@Z (retail 0x0040F7E0: a symbol item is looked up in\n'
 '//   the context\'s symbol map, a miss reported through PersistError 0x009BAA90, anything else read as a float), the statements of\n'
 '//   engine/CPersistTraits.h FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY over this row\'s local parser / string models. Pick-any\n'
 '//   (inline, noinline) like every other copy of that name; the visible body tells VC7.1 that the value is only written through.\n') + t[m.end():]
open(out, 'w').write(t); print('WROTE', out)
