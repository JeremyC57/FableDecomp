"""edit_getters.py (run in a clean worktree): the 14 string getters of NE3_PLAIN_ADDR_1. The source names its string object (an anonymous-namespace object of
the same original file) instead of the typed-in address; the test includes the source and checks which object the getter returns. Writes NUMBER_SYMBOL.tsv."""
import os, re, sys
OUT = sys.argv[1]
R = [l.split() for l in '''00581995 013b8b54 ITEM_NAME_TABLE_STRING 0121A8FB
0058199b 013b8b58 ITEM_ICON_STRING 0121A918
005819a1 013b8b50 ITEM_DESCRIPTION_STRING 0121A8DE
0059b6bc 013b8b88 SELL_ITEM_ICON_STRING 0121AA57
0059b6c2 013b8b7c SELL_ITEM_DESC_STRING 0121AA00
0059b6c8 013b8b8c BUY_ITEM_ICON_STRING 0121AA74
0059b6ce 013b8b80 BUY_ITEM_DESC_STRING 0121AA1D
0059b6d4 013b8b90 WANTED_ITEM_ICON_STRING 0121AA91
0059b6da 013b8b84 WANTED_ITEM_DESC_STRING 0121AA3A
005b34bb 013b8ba0 CLOTHING_ICON_STRING 0121AB05
005b34c1 013b8b9c CLOTHING_DESC_STRING 0121AAE8
005b34c7 013b8b98 CLOTHING_TITLE_STRING 0121AACB
005c2de1 013b8bac WEAPON_DESCRIPTION_STRING 0121AB5A
005c2de7 013b8bb4 WEAPON_TITLE_STRING 0121AB94'''.splitlines()]
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); lines = []
for a, v, n, i in R:
    b = ps[ps.index("Address = '%s'" % a):]; b = b[:b.index('    }')]; g = lambda k: re.search(r"\b%s = '([^']*)'" % k, b)[1]
    p = 'rebuild/src/compiled/' + g('Source'); t = open(p, newline='').read(); nl = '\r\n' if '\r\n' in t else '\n'; c = 'const ' if n == 'WEAPON_DESCRIPTION_STRING' else ''
    t, k = re.subn(r'^// Fidelity:.*(?:\r?\n//   .*)*\r?\n', lambda m: '// Data: %s 0x%s, an anonymous-namespace %sCCharString of the same original file; its initializer is the landed row 0x%s.%s' % (n, v.upper(), c, i, nl), t, flags=re.M); assert k == 1, (a, k)
    t, k = re.subn(r'\*reinterpret_cast<const CCharString\*>\(0x%s\)' % v, n, t, flags=re.I); assert k == 1, (a, k)
    m = re.search(r'^const CCharString& __fastcall (\w+::\w+)\(\)', t, re.M); f = m[1]
    t = t[:m.start()] + 'namespace {%sextern %sCCharString %s;    // 0x%s%s}%s%s' % (nl, c, n, v.upper(), nl, nl, nl) + t[m.start():]; open(p, 'w', newline='').write(t)
    q = 'rebuild/tests/' + g('TestSource')
    open(q, 'w', newline='').write('''// %s returns the file's own %s, and the call leaves the object alone.
#include "../src/compiled/%s"
#include <cstdio>
#include <cstring>
CCharString::CCharString(const char* text, long length) { std::memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
namespace {
%sCCharString %s("x", -1);
%sCCharString other("y", -1);
}
int main()
{
    const CCharString* found = &%s();
    if (found != &%s || found == &other || &%s() != found) { std::printf("FAIL: another object\\n"); return 1; }
    std::printf("%s\\n");
    return 0;
}
''' % (f, n, g('Source'), c, n, c, f, n, f, g('PassPattern')))
    if a[:4] == '005b':   # engine/CTCInventoryClothing.h only names CCharString
        t = open(q, newline='').read(); open(q, 'w', newline='').write(t.replace('#include <cstdio>', '#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n#include <cstdio>', 1))
    lines.append((a, '1', v, '?%s@?A0x00000000@@3VCCharString@@%s' % (n, 'B' if c else 'A'), g('Source')))
open(OUT + '/NUMBER_SYMBOL.tsv', 'w').write('address\toffset\tnumber\tsymbol\n' + ''.join('\t'.join(x[:4]) + '\n' for x in lines)); open(OUT + '/plan.txt', 'w').write(''.join(x[0] + '\t' + x[4] + '\n' for x in lines))
