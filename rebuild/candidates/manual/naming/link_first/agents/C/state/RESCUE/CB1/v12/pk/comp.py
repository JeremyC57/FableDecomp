"""comp.py: compile the LIBPK table rows from R1's text (read only) into pk/obj; flags from R1's catalog and flag lists"""
import os,re,subprocess,sys
D=os.environ['L']+'/v12/pk/'; T=os.environ['S']+'/r2/R1/tree'; R=os.environ['S']+'/r2/R1/'
ps=open(T+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); FL={}
for f in('flags_extra','flags_lists','flags_own'):
    for l in open(R+f+'.tsv'):
        q=l.rstrip('\n').split('\t')
        if re.fullmatch('[0-9a-f]{8}',q[0]): FL[q[0]]=q
E=dict(os.environ,FABLE_ROOT=T,FABLE_REPO=T,PYTHONDONTWRITEBYTECODE='1')
for a in open(D+'rows.lst').read().split():
    o=D+'obj/%s.obj'%a
    if os.path.exists(o): continue
    i=ps.find("Address = '%s'"%a)
    if i<0: print(a,'NOCAT',flush=True); continue
    b=ps[i:ps.index('\n    }',i)]; g=lambda n:(re.search(r"\b%s = '([^']*)'"%n,b) or [0,''])[1]
    s=T+'/rebuild/src/compiled/'+g('Source'); m=re.search(r'^// Flags: *(.*)$',open(s,encoding='latin-1').read(),re.M); fl=g('CompilerFlags') or (m[1].strip() if m else '')
    if a in FL: fl=FL[a][1]
    fl=[x for x in fl.split() if x.startswith('/') and x not in('/O2','/Oy','/W3')]
    try: r=subprocess.run(['nice','-n','19','timeout','170','python3','-I',T+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',s,o,'-I'+T+'/rebuild/include']+fl,capture_output=True,text=True,env=E,cwd=T)
    except Exception as x: print(a,x); continue
    print(a,'ok' if os.path.exists(o) else 'FAIL '+' '.join(re.findall(r'error.*',r.stdout+r.stderr)[:2])[:250],fl,flush=True)
