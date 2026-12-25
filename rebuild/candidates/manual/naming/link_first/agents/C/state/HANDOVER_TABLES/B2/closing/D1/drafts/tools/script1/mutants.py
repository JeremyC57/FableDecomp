import os,shutil
P='SDIR/lanes/CB3/script1/'
M=[{'00cdeb40':('ParentClass(&parent), PMasterData((CQ_SunnyvaleMasterData*)data)','ParentClass(&parent), PMasterData(0)'),'00cdec30':('OnPersist(CPersistContext&)\n{\n','OnPersist(CPersistContext&)\n{\n    PMasterData = 0;\n'),'00cded90':('static CCountedPointer','virtual ~CArcheryCompetitionSignpost() { Game = 0; operator delete(0); }\n        static CCountedPointer'),'00e0d6a0':('0.0f, false, false)','0.0f, true, false)'),'00d8f6d0':('timer.GetTime() == 0','timer.GetTime() != 0'),'00e1bc70':('NumberOfScreamersAlive < 3','NumberOfScreamersAlive < 4'),'00f081e0':('++Data->BanditsHired;','Data->BanditsHired = 1;')},
 {'00cdeb40':('virtual void Init();                                 // slot 2, 0x00CDEC20','                                                     // none'),'00d8f6d0':('Me, sacrifice, 10.0f','sacrifice, Me, 10.0f'),'00e1bc70':(' --ParentClass->NumberOfScreamersAlive;',''),'00f081e0':('> 0.0f','>= 0.0f')}]
for i,m in enumerate(M):
    D=P+f'mut{i}/'; os.makedirs(D+'src',exist_ok=True); os.makedirs(D+'tests',exist_ok=True)
    for r,(a,b) in m.items():
        t=open(P+f'src/{r}.cpp').read(); k=t.rfind(a); assert k>=0,(r,a); open(D+f'src/{r}.cpp','w').write(t[:k]+b+t[k+len(a):]); shutil.copy(P+f'tests/{r}.cpp',D+'tests/')
