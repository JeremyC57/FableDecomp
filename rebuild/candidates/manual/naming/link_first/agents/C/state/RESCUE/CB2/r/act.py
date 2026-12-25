# act.py : helpers for the action kits (headers with an opt-in block for constructors, new headers, rows on the shared headers). Used by C_ACTION_5/gen.py and C_ACTION_6/gen.py
import re,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/'; R='FABLE_RETAIL_'; D='(account C, 2026-12-25)'; X='CCreatureAction_'
def show(p): return os.popen('git -C %s show HEAD:%s 2>/dev/null'%(W,p)).read()
SRC={f.strip()[-12:-4]:f.strip() for f in open(L+'r/files.txt')}
class Kit:
    def __init__(s,k,pre,inc): s.A=L+'r/%s/'%k; s.PRE=pre.split(); s.INC=inc.split(); s.rows=[]; s.done={}
    def write(s,c,h,new=0):
        for d in ('inc',)+(('newinc',) if new else ()): open(s.A+d+'/engine/%s.h'%c,'w').write(h)
    def have(s,c):
        p=s.A+'inc/engine/%s.h'%c; return open(p).read() if s.done.get(c) else show('rebuild/include/engine/%s.h'%c)
    def edit(s,c,decl,branch=None,sw=None):
        """declarations behind <CLASS>_CONSTRUCTORS, first thing in the class; branch: number of the class line with a base (0 = first)"""
        U=c.upper(); h=s.have(c); k=[m for m in re.finditer(r'^class %s ?: ?public \w+ ?\{.*\n'%c,h,re.M)]; assert k,(c,'class line'); k=k[branch or 0]
        assert re.search(r'\{\s*(//.*)?$',k[0].strip()),(c,k[0]); sw=sw or U+'_CONSTRUCTORS'; tail=h[k.end():]
        s.write(c,h[:k.end()]+'#ifdef %s%s\npublic:\n    // Opt-in %s, off by default: constructors as in Ego_r.pdb and FableWin.pdb. Declarations only.\n'%(R,sw,D)+''.join('    '+d+'\n' for d in decl)
            +('#endif\n' if tail.lstrip().startswith(('public:','private:','protected:')) else '#else\nprivate:\n#endif\n')+tail); s.done[c]=1
    def new(s,c,base,binc,body,size,tab,slots,note,inc=(),pre=''):
        U=c.upper()
        s.write(c,'''#ifndef FABLE_ENGINE_%s_H
#define FABLE_ENGINE_%s_H
// %s %s: the whole class for the rows that define its functions or emit its table.
// Table 0x%s, %s slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. %s
%s#include "engine/%s.h"
%sclass %s : public %s {
%s};
FABLE_STATIC_ASSERT(sizeof(%s) == %s);
#endif
'''%(U,U,c,D,tab.upper(),slots,note,pre,binc,''.join('#include "engine/%s.h"\n'%i for i in inc)+'class CThing; class CThingCreatureBase;\n',c,base,body,c,size),1); s.done[c]=1
    def head(s,a,leaf,note):
        t=show(SRC[a]); hd=t.split('\n'); hd=hd[:next(i for i,x in enumerate(hd) if not x.startswith('//'))]
        if leaf: hd=[x for x in hd if not x.startswith('// Leaf:')]; hd.insert(1,'// Leaf: '+leaf)
        hd=[x for x in hd if not x.startswith(('// Header debt:','// Layout: generated action headers flatten'))]   # no longer true: the row uses the shared headers
        x='\n'.join(hd)
        for o,n in FIX.get(a,()): assert x.count(o)==1,(a,o); x=x.replace(o,n)
        return x.split('\n')+[note]
    def put(s,a,c,sw,body,inc=(),leaf=None,pre=None,i0=None):
        U=c.upper(); hd=s.head(a,leaf,'// Class %s: the shared headers in place of the local copies; the class table has retail\'s whole list.'%D)
        d=(s.PRE if pre is None else pre)+[x.replace('{U}',U) for x in sw.split()]; I=(s.INC if i0 is None else i0)+['engine/%s.h'%x for x in inc]+['engine/%s.h'%c]
        open(s.A+'e/%s.cpp'%a,'w').write('\n'.join(hd)+'\n'+''.join('#define %s%s\n'%(R,x) for x in dict.fromkeys(d))+''.join('#include "%s"\n'%x for x in dict.fromkeys(I))+body.replace('@',c)); s.rows.append(a)
    def copy(s,a,c,sw,base,mem,inc=(),tail=''):
        s.put(a,c,sw+' CINTELLIGENTPOINTER_COPY CCREATUREACTIONBASE_COPYCTOR','@::@(const @& other)\n    : %s(other)\n%s{\n}\n'%(base,''.join('    , %s(other.%s)\n'%(m,m) for m in mem.split()))+tail,inc,'??0%s@@QAE@ABV0@@Z'%c)
    def thin(s,a,of,leaf):
        t=show(SRC[a]).split('\n'); hd=t[:next(i for i,x in enumerate(t) if not x.startswith('//'))]; hd=[x for x in hd if not x.startswith('// Leaf:')]; hd.insert(1,'// Leaf: '+leaf); x='\n'.join(hd)
        for o,n in FIX.get(a,()): assert x.count(o)==1,(a,o); x=x.replace(o,n)
        hd=x.split('\n'); p=SRC[of]; hd.append('// Unit %s: the file of 0x%s, whose object emits the class table and with it this function (no code of its own).'%(D,of.upper())); hd.append('#include "../%s"'%p[len('rebuild/'):])
        open(s.A+'e/%s.cpp'%a,'w').write('\n'.join(hd)+'\n'); s.rows.append(a)
    def end(s): open(s.A+'e_rows.txt','w').write('\n'.join(s.rows)+'\n'); print(len(s.rows),'rows',len(s.done),'headers')
DT='''
namespace {
void ReferenceDestructor(@& action) { action.@::~@(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
'''

# header comments that stop being true with the change
FIX={'0078ae30':[(' is a flat pad\n//   struct with no bases, so it is included under an alias and the class below (real base + member types) is pinned to it.','.')],
'00855100':[('\n// Model: local -- engine/CCreatureAction_SpiritAttack.h exists but is data-only (vptr flattened into a word), which cannot carry the virtual destructor chain.',''),(' in a TU that constructs the class: MakeOne is that\n//   construction, nothing more.',' in a TU that constructs the class.')],
'0062e020':[(' Local model: the generated engine headers carry the flattened Ego_r layout.','')],
'006df920':[(' engine/CCreatureActionBase.h carries the PDB size and a flattened vptr, so the base is\n//   modelled locally at its retail size; CCountedPointer is engine/CCountedPointer.h.','')],
'00843f50':[(', so `this` is modelled locally\n// under #pragma pack(1) with the retail offsets','; the shared header has\n// the retail offsets')],
'0084c900':[(', so `this` is modelled locally under\n// #pragma pack(1) with the retail offsets','; the shared header has\n// the retail offsets')],
'00982750':[('// No engine header for this class; modelled locally (retail CCreatureActionBase is 0xa8 bytes, see PerformAction 0x008491E0).','// Retail CCreatureActionBase is 0xa8 bytes, see PerformAction 0x008491E0.')],
'0085bba0':[(" The row keeps HEAD's local model (base sizeof 0x114);\n// engine/CCreatureActionHeroRunningStop.h has a retail opt-in (FABLE_RETAIL_CCREATUREACTIONHERORUNNINGSTOP_VIRTUAL_MODEL) this row is not ported to.",'')],
'008bcd60':[(' and `this` is modelled locally; member names','; member names')],
'008ec700':[(' Retail CCombatActionBase is 0x114 bytes (the PDB build is larger): modelled locally.',' Retail CCombatActionBase is 0x114 bytes (the PDB build is larger).')],
'008bb670':[('// Layout: engine/CCreatureAction_CastPhysicalShieldSpell.h has the members at the PDB\'s +0x12c..; retail CCombatActionBase is\n// 0x114 bytes, so `this` is modelled locally at','// Layout: retail CCombatActionBase is 0x114 bytes (the PDB build is larger), so the members are at')],
'00977290':[(' The engine header\n// (CCombatAction_WillEnflameInto.h, base sizeof 0x12c) disagrees with the retail base size 0x114, so the\n// layout is modelled locally with the PDB member name.',''),(' fable_string.h declares the constructor\n// without the default, so the string is modelled locally (same ctor/dtor addresses).','')]}
