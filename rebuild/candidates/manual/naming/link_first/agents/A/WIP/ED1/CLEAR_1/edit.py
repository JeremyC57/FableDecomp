"""edit.py [ROOT] : kit E1_CLEAR_1 : B's finished texts of the landed clear() pairs (plan O2_CLEARA, without 00756d00 / 007560c0 / 007563e0) and ED1's clear() rows with their caller 007ae3d0 (texts from ../TYPED_1/edit.py)."""
import os,sys,glob,re,json
K=os.environ['KEEP']+'/CLEAR_1/'; root=sys.argv[1] if len(sys.argv)>1 else '.'
src=lambda a:glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
code=open(os.environ['KEEP']+'/TYPED_1/edit.py').read(); i=code.index('for a,s in OUT.items()'); argv=sys.argv; sys.argv=['x',root]; exec(code[:i]); K=os.environ['KEEP']+'/CLEAR_1/'
HOLD='006daec0 00801570 008015b0'.split()   # their unit's 51-byte copy of the tree's clear differs from the size-form home and no landed row emits the same copy (main asked)
LATER='0047c880 0047cae0 0056dfe0 00783d90 00783e20'.split()   # their _M_erase rows 0047c6a0 0056de50 00782fe0 need the tree's name first: E1_TYPED_1
OUT={a:s for a,s in OUT.items() if BASIS[a][3]=='clear' and a not in LATER+HOLD}
t_=txt('00638e50'); leaf_=re.search(r'// Leaf: (\S+)',t_)[1]; why_='Two bodies over that callee: this lower one is the tree\'s, 0x00638E50 in a later unit the container\'s (EXTRA_RULES 2026-12-23, two units).'
OUT['004ab570']=wrap('std::_Rb_tree::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x004A9CB0 on the root, then the header reset and the count zeroed')+'// Leaf: %s\n'%leaf_+wrap('Retail: Fable.exe (TLC, VC7.1) @ 0x004AB570, 51 bytes.')+wrap('Type: that of the landed callee 0x004A9CB0 (set<long>). '+why_+' STLport instances are in no PDB name set: descriptive_names.tsv.')+wrap('Was the generated name ?clear_004ab570@@YIXPAVCTCCarryable@@@Z.')+t_[t_.index('#define'):].rstrip('\n')+'\n'
BASIS['004ab570']=(leaf_,'std','std::_Rb_tree','clear',why_,'004a9cb0')
why_='The tree\'s own clear, as its operator= 0x00432B38 and erase 0x004753D4 call it; the container\'s clear is 0x00674790.'
TR_='std::_Rb_tree<CCharString, std::pair<CCharString const, long >, std::_Select1st<std::pair<CCharString const, long > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, long > > >'
leaf_=re.search(r'// Leaf: (\S+)',txt('00674790'))[1]
OUT['0043027a']=wrap('std::_Rb_tree::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x0043020A on the root, then the header reset and the count zeroed')+'// Leaf: %s\n'%leaf_+wrap('Retail: Fable.exe (TLC, VC7.1) @ 0x0043027A, 41 bytes, size-optimised unit.')+wrap('Type: that of the landed callee 0x0043020A (map<CCharString, long>). '+why_+' STLport instances are in no PDB name set: descriptive_names.tsv.')+wrap('Was the stand-in ?OnKill@T@@QAEXXZ, whose callee had an invented name too.')+'''#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_map.h"

template void %s::clear();
'''%TR_
BASIS['0043027a']=(leaf_,'std','std::_Rb_tree','clear',why_,'0043020a')
EMIT=dict(x.split(':') for x in '00674790:004304e0 0067b160:00678460 0067b2e0:00678460'.split()); PKD=['address\tsymbol\temitter']
for s_,((a,h_),_) in json.load(open(os.environ['L']+'/emitters.json')).items():
    if a in EMIT:
        i_=OUT[a].index('#define'); OUT[a]=OUT[a][:i_]+'// Pick-any: %s -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x%s\'s copy; its home 0x%s is the size form (EXTRA_RULES 2026-12-18)\n'%(s_,EMIT[a].upper(),h_.upper())+OUT[a][i_:]; PKD.append('\t'.join((a,s_,EMIT[a])))
open(K+'PKD.tsv','w').write('\n'.join(PKD)+'\n')
for a,s in OUT.items(): open(root+'/'+src(a),'w').write(s)
exec(code[code.index("f=src('007ae3d0')"):code.index('import json; json.dump')])
B=[os.path.basename(f)[:8] for f in sorted(glob.glob(K+'B/*.cpp'))]
for a in B:
    assert a not in OUT; open(root+'/'+src(a),'w',encoding='utf-8',errors='surrogateescape',newline='').write(open(K+'B/%s.cpp'%a,encoding='utf-8',errors='surrogateescape',newline='').read())
rows=sorted(OUT)+['007ae3d0']+B; open(K+'rows.txt','w').write('\n'.join(rows)+'\n'); json.dump({a:BASIS[a] for a in OUT},open(K+'basis.json','w')); print(len(OUT),'own',len(B),'of B',len(rows),'rows')
