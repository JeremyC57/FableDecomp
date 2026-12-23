"""edit_rest.py (run after edit_getters.py): 0x0088FC40 / 0x0088FC50 (the two map getters) and 0x012240A0 (GDefStringTable) with engine/CDefStringTable.h"""
import re, sys
OUT = sys.argv[1]; W = lambda p, t: open(p, 'w', newline='').write(t); num = []
M = 'V?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@'
for a, slot, m, v, n in (('0088fc40', 885, 'GetActiveGossipCategories', '013bae2c', 'ActiveGossipCategories'), ('0088fc50', 889, 'GetIsGossipForPlayer', '013bae38', 'IsGossipForPlayer')):
    f = '00/88/CGameScriptInterface_%s_%s' % (m, a); A = a.upper()
    W('rebuild/src/compiled/%s.cpp' % f, '''// CGameScriptInterface::%(m)s() -- the static map CTCAIScratchpad::%(n)s
// Leaf: ?%(m)s@CGameScriptInterface@@UAEAB%(M)sXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x%(A)s, 6 bytes: mov eax, offset %(n)s ; ret. No direct caller: slot %(slot)d of the CGameScriptInterface vtable 0x01260F0C.
// Name: Ego_r.pdb + FableWin.pdb ?%(m)s@CGameScriptInterface@@UAEABV?$map@...XZ (engine/CGameScriptInterface.h slot %(slot)d); the slot behind it holds the overload that takes a name.
//   Was the free stand-in CGameScriptInterface_%(m)s, which returned the address as a number.
// Data: CTCAIScratchpad::%(n)s 0x%(V)s (Ego_d.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_BOOL_MAPS
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

const std::map<CCharString, bool>& CGameScriptInterface::%(m)s()
{
    return CTCAIScratchpad::%(n)s;
}
''' % dict(m=m, n=n, M=M, A=A, V=v.upper(), slot=slot))
    num.append((a, '1', v, '?%s@CTCAIScratchpad@@2%sA' % (n, M), f + '.cpp'))
p = 'rebuild/include/engine/CDefStringTable.h'; t = open(p, newline='').read(); k = 'class CDefStringTable {\npublic:\n'; assert t.count(k) == 1
W(p, t.replace(k, k + '''#ifdef FABLE_RETAIL_CDEFSTRINGTABLE_CTOR_DTOR
    // opt-in (row 0x012240A0, the initializer of GDefStringTable): Ego_r.pdb ??0CDefStringTable@@QAE@XZ and ??1CDefStringTable@@QAE@XZ. Declarations only.
    CDefStringTable();                                     // 0x009D4DB0
    ~CDefStringTable();                                    // 0x009D4E90
#endif
'''))
p = 'rebuild/src/compiled/01/22/staticinit_GDefStringTable_012240a0.cpp'; t = open(p, newline='').read(); i = t.index('class CDefStringTable { public:')
t = t[:i].replace("the object's name is descriptive, its\n// real identifier is not recoverable.", "the object is the PDB's\n// GDefStringTable, 0x38 bytes (engine/CDefStringTable.h).") + '''#define FABLE_RETAIL_CDEFSTRINGTABLE_CTOR_DTOR
#include "engine/CDefStringTable.h"

CDefStringTable GDefStringTable;    // 0x013CA828
'''; assert '0x38 bytes' in t; W(p, t)
open(OUT + '/NUMBER_SYMBOL.tsv', 'a').write(''.join('\t'.join(x[:4]) + '\n' for x in num)); open(OUT + '/plan2.txt', 'w').write(''.join(x[0] + '\t' + x[4] + '\n' for x in num))
