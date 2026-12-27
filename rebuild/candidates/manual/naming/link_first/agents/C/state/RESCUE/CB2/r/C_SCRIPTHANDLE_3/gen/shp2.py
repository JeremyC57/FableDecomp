import glob,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/var/'
T='if (IsActiveThreadTerminating()) return _Fail_Val.Return();\n'
for p in glob.glob(R+'*.cpp'):
    t=open(p).read(); w=lambda n,x: open(p[:-4]+n+'.cpp','w').write(x)
    e=t.replace('    while (true) {\n        '+T,'    while (true) {\n        if (IsActiveThreadTerminating()) break;\n'); assert e!=t; os.remove(p)
    w('E',e); w('F',e.replace('    while (true) {\n','    for (;;) {\n'))
    w('H',e.replace('        previous = target;\n        Game->NewScriptFrame();\n','        previous = target;\n        Game->NewScriptFrame();\n').replace('break;\n','return _Fail_Val.Return();\n',1).replace('    while (true) {\n','    do {\n').replace('        Game->NewScriptFrame();\n    }','        Game->NewScriptFrame();\n    } while (true);'))
    w('I',e.replace('return _Fail_Val.Return();','return;'))
