import os,sys,glob,subprocess
K=os.environ['KEEP']; L=os.environ['L']; A='008e1580'; p=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%A)[0]; base=open(p).read()
C="    FlameStartPos = flame_start_pos;\n    FlameEndPos = flame_end_pos;\n"
comp="".join("    Flame%sPos.%s = flame_%s_pos.%s;\n"%(a,c,a.lower(),c) for a in('Start','End') for c in 'XYZ')
F=lambda *f: lambda s: s.replace('#define FABLE_RETAIL_CCHARSTRING\n','#define FABLE_RETAIL_CCHARSTRING\n'+''.join('#define %s\n'%x for x in f),1)
V={'comp':lambda s:s.replace(C,comp),
 'len_if':F('FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE'),
 'comp+len_if':lambda s:V['comp'](V['len_if'](s)),
 'comp+nullret':lambda s:V['comp'](F('FABLE_RETAIL_CCHARSTRING_GETASCHARARRAY_NULLRETURN')(s)),
 'comp+ifelse':lambda s:V['comp'](F('FABLE_RETAIL_PASS22_CCHARSTRING_GETASCHARARRAY_ORIGINAL_IFELSE')(s))}
B="    FlameActive = false;\n    FlameStartPercentage = burn_start_percentage;\n    FlameStopPercentage = burn_stop_percentage;\n"
T=B.split('\n')[:3]
def o(*i): return lambda s: V['comp'](s).replace(B,'\n'.join(T[k] for k in i)+'\n')
V['o120']=o(1,2,0); V['o102']=o(1,0,2); V['o021']=o(0,2,1); V['o210']=o(2,1,0)
one=lambda sep: "".join("    "+sep.join("Flame%sPos.%s = flame_%s_pos.%s"%(a,c,a.lower(),c) for c in 'XYZ')+";\n" for a in('Start','End'))
V['comma']=lambda s:s.replace(C,one(', '))
V['ctor']=lambda s:s.replace(C,"".join("    Flame%sPos = C3DVector(flame_%s_pos.X, flame_%s_pos.Y, flame_%s_pos.Z);\n"%(a,a.lower(),a.lower(),a.lower()) for a in ('Start','End')))
V['copy']=lambda s:s.replace(C,"".join("    Flame%sPos = C3DVector(flame_%s_pos);\n"%(a,a.lower()) for a in ('Start','End')))
V['init']=lambda s:s.replace(C,"".join("    Flame%sPos.Initialise(flame_%s_pos.X, flame_%s_pos.Y, flame_%s_pos.Z);\n"%(a,a.lower(),a.lower(),a.lower()) for a in ('Start','End')))
V['helper']=lambda s:s.replace(C,"    Assign(FlameStartPos, flame_start_pos);\n    Assign(FlameEndPos, flame_end_pos);\n").replace('namespace NCreatureMode {\n','static inline C3DVector& Assign(C3DVector& a, const C3DVector& b) { a.X = b.X; a.Y = b.Y; a.Z = b.Z; return a; }\nnamespace NCreatureMode {\n',1)
V['init+li']=lambda s:V['init'](V['len_if'](s))
V['helper+li']=lambda s:V['helper'](V['len_if'](s))
nn=[l.strip() for l in open(K+'/MODES_1/newnames.txt') if l.strip() and l[0]!='#']
try:
    for v in sys.argv[1:] or V:
        s=V[v](base); assert s!=base,v; open(p,'w').write(s)
        o=L+'/m1/v'; os.makedirs(o,exist_ok=True); subprocess.run(['nice','-n','10','python3',K+'/objs.py',o,A],capture_output=True)
        r=subprocess.run(['python3',K+'/own.py',L+'/m1/h',o,A]+nn,capture_output=True,text=True).stdout.splitlines(); print(v,r[0][:150])
finally: open(p,'w').write(base)
