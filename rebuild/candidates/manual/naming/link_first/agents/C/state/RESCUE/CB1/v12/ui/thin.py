"""thin.py UNIT ROW...: src/ROW.cpp becomes an Option S thin row of the unit (head lines kept, its TU text replaced)"""
import os,re,sys
D=os.environ['L']+'/v12/ui/'; rows={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(D+'rows.tsv')}
rd=lambda p:open(D+p,encoding='latin-1').read()
k=sys.argv[1]; uc=[l for l in rd('src/%s.cpp'%k).split('\n') if l.startswith('// Leaf:')][0]
both='~' in rd('src/%s.cpp'%k).split('namespace NUISystem {')[-1]
for a in sys.argv[2:]:
    b='src.bak1/' if os.path.exists(D+'src.bak1/%s.cpp'%a) else 'src.bak2/'
    s=rd(b+'%s.cpp'%a); h=s[:re.search(r'(?m)^#',s).start()]
    h=re.sub(r"(?m)^// TU: [^\n]*\n(?://   [^\n]*\n)*",'',h); h=re.sub(r"(?m)^// (?:not part of the retail body|Scaffolding|Fidelity)[^\n]*\n",'',h)
    h=re.sub(r"(VC7\.1 (?:emits the thunk|names the slot-0 entry of a class with no array delete `\?\?_E` and emits the thunks) in the TU that defines the virtual\n?(?:// )? ?destructor \(precedent:[\s\S]*?0x0053FC20\))[\s\S]*?both thunks\.",lambda m:m[1]+'.',h)
    lf=re.search(r'(?m)^// Leaf: (\S+)',h).group(1); c=re.search(r'\?\?_?\w(C[A-Za-z]+)',lf).group(1)
    if lf.startswith('??_'):
        n='''// TU: VC7.1 emits the %s beside the class's tables, in a TU whose code stores them. The constructor 0x%s ??0%s@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
'''%('deleting destructor' if lf.startswith('??_G') else 'thunks and the deleting destructor',k.upper(),c)
    else:
        n='''// TU: the destructor stands beside the constructor 0x%s in one translation unit: the class's deleting destructor expands it, so each unit that writes the
//   class's tables needs its body, and the body may be defined once only. That unit is included below; this row has no code of its own (an Option S thin row).
'''%k.upper()
    open(D+'src/%s.cpp'%a,'w',encoding='latin-1',newline='').write(h.rstrip('\n')+'\n'+n+'#include "../src/compiled/%s"\n'%rows[k][2].replace('rebuild/src/compiled/',''))
    fk,fa=[(rows[x][3] if len(rows[x])>3 else '').replace('none','') for x in (k,a)]
    if fk!=fa: print('FLAGS',a,fa,'unit',k,fk)
