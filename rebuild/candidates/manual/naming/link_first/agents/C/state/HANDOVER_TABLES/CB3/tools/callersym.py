# callersym.py KIT: for each renamed function of the kit every direct caller in Fable.exe: the landed row around it and the name its HEAD object uses for that call (objects from nv/nn/union or compiled into nv/ovlo/h)
import os,sys,re,struct,subprocess,bisect
L=os.environ['L']; LT=os.environ['LT']; os.chdir(os.environ['W']); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']; import decl_check as DC, census_pairs as CP
import importlib.util as U; sp=U.spec_from_file_location('tk',L+'/tools/thinck.py'); tk=U.module_from_spec(sp); sp.loader.exec_module(tk)
ent=CP.catalog('.'); A=sorted(int(a,16) for a in ent if re.fullmatch(r'[0-9a-f]{8}',a)); K=sys.argv[1]; mine=set(open(f'{L}/in/{K}/rows.txt').read().split())
for l in open(f'{L}/nv/ed/{K}.facts'):
    a,p,pd,pe,cs,nt,o,n=l.rstrip('\n').split('\t')
    for c in cs.split():
        if c in('none','?') or len(c)>6 and c>'1230000': continue
        c=int(c,16); r='%08x'%A[bisect.bisect_right(A,c)-1]
        if r in mine: continue
        h=f'{L}/nv/ovlo/h/{r}.obj'; os.makedirs(L+'/nv/ovlo/h',exist_ok=True)
        if not os.path.exists(h): subprocess.run(['timeout','90','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[r]['Source'],h]+[f for f in (ent[r].get('CompilerFlags') or '').split() if f not in('none','(none)')],capture_output=True,env={**os.environ,'FABLE_ROOT':os.getcwd()})
        if not os.path.exists(h): print(a,r,'NOOBJ'); continue
        sc,sy=DC.read(h); hit=None
        for s in sc:
            for of,j,ty in s['rel']:
                if of==c+1-int(r,16) and ty==20: hit=hit or []; hit.append(sy[j]['name'])
        st='NEW' if hit and n in hit else 'OLD' if hit and o in hit else 'NOCALL' if not hit else 'OTHER'
        print(a,r,'%x'%c,st,(hit or [''])[0][:140] if st!='NEW' else '')
