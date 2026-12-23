import subprocess,glob
subprocess.run(['python3','../tools/apply_edits.py','00cf88c0','00cfbdd0','00e5f6b0','00ce6c80','00ce0260'])
f=glob.glob('rebuild/src/compiled/00/ce/*_00ce6c80.cpp')[0]; t=open(f,newline='').read(); a='    virtual void RegisterMain();\n    virtual void Main();'; assert t.count(a)==1; open(f,'w',newline='').write(t.replace(a,'    virtual void Slot5();\n    virtual void RegisterMain();\n    virtual void Main();'))
f=glob.glob('rebuild/src/compiled/00/ce/*_00ce0260.cpp')[0]; t=open(f,newline='').read(); a='private:\n    virtual void Init();'; assert t.count(a)==1; open(f,'w',newline='').write(t.replace(a,a+'\n    virtual ~CLadyGreysBed();'))
