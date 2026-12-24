"""basedtor.py ROW...: the destructors of CEngineInternalPrimitiveBase / CEnginePersistentPrimitiveBase inline, as landed CEngineInternalPrimitiveBase.h has them (retail's ??_G copies have them expanded)"""
import sys,glob,re
for a in sys.argv[1:]:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(f,newline='').read(); o=t
    t=re.sub(r'(virtual ~CE(?:ngineInternalPrimitive|nginePersistentPrimitive)Base\(\));',r'\1 { }',t)
    m='#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE\n'
    if m in t and 'PARTICLE_GROUP_DESTRUCTOR_PASS29' not in t: t=t.replace(m,m+'#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29\n',1)
    if t!=o: open(f,'w',newline='').write(t); print(a,'edited')
