import glob,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/var/'
T='if (IsActiveThreadTerminating()) return _Fail_Val.Return();\n'
for p in glob.glob(R+'*.cpp'):
    t=open(p).read(); w=lambda n,x: (x!=t or n=='0') and open(p[:-4]+n+'.cpp','w').write(x)
    b='    while (true) {\n        '+T; assert b in t
    w('A',t.replace(b,'    while (!IsActiveThreadTerminating()) {\n'))
    w('B',t.replace('return _Fail_Val.Return();','return;').replace('    TRetVoid _Fail_Val;\n',''))
    w('C',t.replace('    while (true) {\n','    for (;;) {\n').replace('return _Fail_Val.Return();','return;').replace('    TRetVoid _Fail_Val;\n',''))
    w('D',t.replace('        Game->NewScriptFrame();\n    }','        Game->NewScriptFrame();\n        '+T+'    }').replace(b,'    while (true) {\n').replace('    CScriptThing target;','    '+T+'    CScriptThing target;',1))
    w('E',t.replace('        } else if (previous.IsAlive() && target.IsDead()) {','        } else if (previous.IsAlive() && target.IsDead() && true) {').replace(b,'    while (true) {\n        if (IsActiveThreadTerminating()) break;\n'))
    w('G',t.replace('        '+T+'            if (healthBar >= 0)','            if (healthBar >= 0)').replace('            Game->DisplayQuestInfo(true);','            '+T+'            Game->DisplayQuestInfo(true);'))
