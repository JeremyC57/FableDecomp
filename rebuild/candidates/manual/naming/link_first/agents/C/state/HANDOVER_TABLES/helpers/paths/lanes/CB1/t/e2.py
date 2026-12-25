import os,subprocess
W=os.environ['L']+'/headtree';V=os.environ['L']+'/v9/'
def g(a):
    f=subprocess.check_output(['git','-C',W,'ls-files','rebuild/src/compiled/*_%s.cpp'%a],text=True).strip(); return subprocess.check_output(['git','-C',W,'show','origin/FullDecomp-C:'+f],text=True)
def r(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
OD='    static void __fastcall operator delete(void* object);   // 0x00BEB550\n'
ON='    static void* __fastcall operator new(unsigned int size);   // 0x00BEB540 (sub-primitive pool)\n'
for a,c in(('00bb6ab0','CEngineSubPrimitiveWeatherMask'),('00bba340','CEngineSubPrimitiveDecal'),('00bcc700','CEngineSubPrimitiveWeaponTrail')):
    t=g(a); t=r(t,ON,ON+OD); t=r(t,'    virtual ~%s();\n'%c,''); open(V+a+'.cpp','w').write(t)
t=g('00b98b40'); t=r(t,'    CEngineSubPrimitiveBase(CEngineInternalPrimitiveBase* parent) : Parent(parent), NextSubPrimitive(0) { }\n','    CEngineSubPrimitiveBase(CEngineInternalPrimitiveBase* parent) : Parent(parent), NextSubPrimitive(0) { }\n'+OD); t=r(t,'    virtual ~CEngineSubPrimitiveMeshBase();\n',''); open(V+'00b98b40.cpp','w').write(t)
o='    static void* __fastcall operator new(unsigned int size);   // 0x00BEB540 (Ego_r.pdb / FableWin.pdb ??2CEngineSubPrimitiveBase@@SIPAXI@Z)\n'
t=g('00be1ba0'); t=r(t,o,o+OD); open(V+'00be1ba0.cpp','w').write(t)
t=g('00aab850'); t=r(t,'    CCharString();                                 // 0x0099E4B0\n','    CCharString();                                 // 0x0099E4B0\n    ~CCharString();                                // 0x0099EAE0\n'); open(V+'00aab850.cpp','w').write(t)
