#!/usr/bin/env python3
"""gen_defdtor.py ADDR CLASS VTABLE CALLER OUT : implicit-destructor row source for a CParentDefClassBase-derived def class (members from Ego_r layout)."""
import sys, os, re
a, c, vt, caller, out = sys.argv[1:6]
W = os.environ['FABLE_ROOT']
mem = []
for l in open(W + '/ghidra_out/struct_layouts_egor.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if q[0] == c and len(q) >= 5 and q[4] != '_padding_': mem.append((int(q[2]), q[3], q[4]))
def decl(t, n):
    m = re.match(r'vector<(.+),std::allocator<.+>_>$', t)
    if m: return 'std::vector<%s> %s;' % (m.group(1), n)
    m = re.match(r'(.+)\[(\d+)\]$', t)
    if m: return '%s %s[%s];' % (m.group(1), n, m.group(2))
    return '%s %s;' % (t, n)
body = '\n'.join('    ' + decl(t, n) for _, t, n in mem)
extra = sys.argv[6] if len(sys.argv) > 6 else ''
src = '''// %(c)s::~%(c)s() -- the compiler-generated destructor: the members' destructors in reverse order (STLport vectors free their storage), then the out-of-line ~CParentDefClassBase
// Leaf: ??1%(c)s@@UAE@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x%(A)s. Identity: its only caller is the scalar deleting destructor 0x%(CALLER)s in slot 0 of vtable 0x%(vt)s,
//   RTTI .?AV%(c)s@@ : CParentDefClassBase (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??1%(c)s@@UAE@XZ.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), CParentDefClassBase::~CParentDefClassBase 0x00430300 (Ego_r.pdb / FableWin.pdb ??1CParentDefClassBase@@UAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: Ego_r.pdb %(c)s members, at the retail offsets (the retail CParentDefClassBase is 0x39 bytes and STLport containers
//   are smaller than the Ego_r Dinkumware ones). No engine header models %(c)s, so it is declared here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefString.h"
class CPersistContext;
%(extra)s
class %(c)s : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    %(c)s();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
%(body)s
};

// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void Destroy%(c)s(%(c)s* def)
{
    def->%(c)s::~%(c)s();
}
''' % dict(c=c, A=a.upper(), CALLER=caller.upper(), vt=vt, body=body, extra=extra)
open(out, 'w', newline='').write(src)
