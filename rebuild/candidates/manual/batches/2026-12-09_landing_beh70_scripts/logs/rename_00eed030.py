import subprocess
o='00/ee/unattributed_PersistTransferTimeDisplayActive00eed030_00eed030'; n='00/ee/NScriptCGlobalToggleTimeDisplayScript_OnPersist_00eed030'
subprocess.run(['git','mv',f'rebuild/src/compiled/{o}.cpp',f'rebuild/src/compiled/{n}.cpp'],check=True)
subprocess.run(['git','mv',f'rebuild/tests/{o}_test.cpp',f'rebuild/tests/{n}_test.cpp'],check=True)
p='rebuild/build_candidates.ps1'; t=open(p,newline='').read()
for a,b in ((f"Source = '{o}.cpp'",f"Source = '{n}.cpp'"),(f"TestSource = '{o}_test.cpp'",f"TestSource = '{n}_test.cpp'")):
    assert t.count(a)==1,a; t=t.replace(a,b)
open(p,'w',newline='').write(t); print('rename ok')
