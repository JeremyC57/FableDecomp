"""pieces.py OUT.tsv : the kit's own pieces of text that steer the compiler (helpers, pragmas, declared specializations), each taken out once; own function and every copy with a home by pk_all."""
import os,re,sys
sys.argv=[sys.argv[0],sys.argv[1]]; code=open(os.environ['S']+'/lanes/ED7/nc/steer.py').read(); exec(code.split('base={}')[0])
D1=lambda p,fl=re.M: (lambda x: re.sub(p,'',x,flags=fl))
line=lambda p: D1(r'^[^\n]*'+p+r'[^\n]*\n')
X=[('00af6550','helper DestroyDirectly',D1(r'^namespace \{\ntemplate <class T> void DestroyDirectly.*?^\}\n',re.M|re.S)),
('00bbdad0','helper UseObject',line(r'template void UseObject')),
('00c3d7b0','helper CreateListeners',line('static CCodaListener\* CreateListeners')),
('00c3f760','helper CreateVoices',line('static CSalSw2DVoice\* CreateVoices')),
('00f38990','helper ReferenceDestructor<CSurfaceCompositor>',line(r'template void ReferenceDestructor<CSurfaceCompositor>')),
('00f38990','helper ReferenceDestructor<CRenderTarget>',line(r'template void ReferenceDestructor<CRenderTarget>')),
('00eb3ba0','noinline on IsValid',line(r'^__declspec\(noinline\)')),
('00eb3ba0','size mode round IsValid',line('#pragma optimize')),
('00f35b40','auto_inline(off) round ~CEntityScriptBase',line('#pragma auto_inline')),
('00f3a890','inline_depth(0) round the resize call',line('#pragma inline_depth')),
('00f3a890','declared specialization vector<unsigned long>::operator=',line(r'^namespace std \{ template<> vector<unsigned long>&')),
('00d17a80','size mode at the end of the file',line(r'#pragma optimize\("s", on\)')),
('00d17a80','specialized constructor of CSpawnedFunc',D1(r'^template <> inline CSpawnedFunc<NScript::CQ_BountyHuntScript>::CSpawnedFunc\(.*?^\}\n',re.M|re.S)),
('00cd34c5','frame pointer left out again behind the row',line(r'#pragma optimize\("y", on\)')),
('0121a7ca','speed mode at the end of the file',line(r'#pragma optimize\("", on\)')),
('01228ed8','speed mode at the end of the file',line(r'#pragma optimize\("", on\)')),
('0121f86f','helper ReferenceDestructorIterator',D1(r'^void ReferenceDestructorIterator\(\).*\n^void \(\*const s_reference.*\n')),
('00e621f0','declared specialization vector<CScriptThing>::_M_insert_overflow',D1(r'^template <> void vector<CScriptThing>::_M_insert_overflow.*?;.*?\n',re.M|re.S)),
('00e64210','declared specialization vector<CScriptThing>::push_back',D1(r'^template <> void vector<CScriptThing>::push_back.*\n')),
('00e64210','declared specialization ~vector<CScriptThing>',D1(r'^template <> std::vector<CScriptThing, std::allocator<CScriptThing> >::~vector.*\n')),
('00ee8870','declared specialization map<CCharString, bool>::operator[]',line(r'template <> bool& map<CCharString, bool>')),
('00f2d6e0','declared specialization vector<CCharString>::erase',D1(r'^template <> std::vector<CCharString>::iterator std::vector<CCharString>::erase.*\n')),
]
T={a:open(src(a)).read().replace('\r\n','\n') for a,_,_ in X}
with F.ThreadPoolExecutor(3) as E:
    B=dict(zip(T,E.map(lambda a:run(a,'pb_'+a,T[a]),T)))
    R=list(E.map(lambda i:None if X[i][2](T[X[i][0]])==T[X[i][0]] else run(X[i][0],'pv_%d'%i,X[i][2](T[X[i][0]])),range(len(X))))
o=open(sys.argv[1],'w'); o.write('row\tpiece\twith\twithout\tcopies that change\n')
for (a,n,_),r in zip(X,R):
    if r is None: o.write('%s\t%s\t\tNOT CHANGED\t\n'%(a,n)); continue
    b,C=B[a][1],r[1]; ch=['0x%s %s bytes'%(C[k][1].upper(),C[k][2]) for k in sorted(C) if C[k][0]!='EQ' and b.get(k,('EQ',))[0]=='EQ']
    gone=['0x%s gone'%b[k][1].upper() for k in sorted(b) if k not in C]; new=['0x%s written'%C[k][1].upper() for k in sorted(C) if k not in b and C[k][0]=='EQ']
    o.write('%s\t%s\t%s\t%s\t%s\n'%(a,n,B[a][0],r[0],'; '.join(ch+gone+new)))
print('PIECESEND')
