import glob,re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/var/'
for p in glob.glob(R+'*.cpp'):
    t=open(p).read(); m=re.search(r'    if \((ParentClass\.\w+)\.IsValid\(\)\) \1\.Release\(\);\n',t); assert m,p
    h=m.group(1); H='CScriptGameResourceObjectScriptedThingBase'
    w=lambda n,x: open(p[:-4]+n+'.cpp','w').write(x)
    w('R',t.replace(m.group(0),'    {\n        %s& handle = %s;\n        if (handle.IsValid()) handle.Release();\n    }\n'%(H,h)))
    w('P',t.replace(m.group(0),'    if (%s* handle = &%s) {\n        if (handle->IsValid()) handle->Release();\n    }\n'%(H,h)))
