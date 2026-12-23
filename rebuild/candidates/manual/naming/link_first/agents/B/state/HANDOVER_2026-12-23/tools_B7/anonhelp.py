# anonhelp.py KDIR ADDR.. : puts a scaffolding helper into an anonymous namespace (landed form nf86)
import re,sys
B='LANEROOT/p9_b7/'; k=sys.argv[1]
M='// Fidelity: scaffolding, not retail: '
for a in sys.argv[2:]:
    p=B+k+'/p/%s.cpp'%a; t=open(p).read().rstrip('\n')+'\n'
    if re.search(r'namespace \{\n[^\n]*\b(Fable_Create|NewArray_|Destroy|DeleteAction|EmitString)',t): print('done',a); continue
    m=re.search(r'^(?:const )?[\w:<>, ]+[&*]* ?\(\*Fable_Keep_%s\)\([^;]*;\n'%a,t,re.M)
    if m:
        t=t[:m.start()]+t[m.end():]
        if 'Fidelity: scaffolding' not in t: t=t.replace('namespace {\n',M+'never called, makes the compiler emit the copy.\nnamespace {\n',1)
    else:
        m=re.search(r'^[^\n/#]*\b(Fable_Create_\w+|NewArray_\w+|Destroy\w+|DeleteActionList|EmitStringPair\w+)\([^)]*\)[^\n]*(?:\{[^\n]*\}\n|\n\{\n.*?\n\}\n)',t,re.M|re.S); assert m,a
        t=t[:m.start()]+('' if 'Fidelity: scaffolding' in t else M+'never called, makes the compiler emit the copy.\n')+'namespace {\n'+m[0]+'}\n'+t[m.end():]
    open(p,'w').write(t); print('==',a); print(t[-520:])
