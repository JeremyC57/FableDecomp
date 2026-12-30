"""alone.py LANE [ROW..]: the way of step 4 (verify_and_land.py): each test object is linked alone first; when that links, the row's own object would never be used -> REPORTED; then with the row's object and run"""
import sys,os,re,subprocess
L='SCRATCH/lanes/CD2/'; W='SCRATCH/lanes/CD2/tree'; B=L+sys.argv[1]+'/'
sys.path.insert(0,W+'/tools/decomp_pipeline'); os.environ['FABLE_HDR_OVERLAY']=B+'t/rebuild/include'; import verify_and_land as V
env=V.env(); P=B+'out/alone/'; os.makedirs(P,exist_ok=True); PS=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); R=sys.argv[2:] or open(B+'rows.txt').read().split(); bad=0
for r in R:
    b=PS[PS.index("Address = '%s'"%r):] if "Address = '%s'"%r in PS else ""; pat=(re.search(r"PassPattern = '([^']*)'",b) or [0,r+"_TEST PASS"])[1]; o=P+r+'.t.obj'; x=P+r+'.exe'
    V.cl(['/nologo','/c','/Od','/W3',f'/Fo{o}',B+f'tests/{r}.cpp'],env); say=[]
    for ex in ([],[B+f'obj/n/{r}.obj']):
        if os.path.exists(x): os.remove(x)
        V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{x}']+ex+[o],V.toolset_env(env))
        if not ex: 
            if os.path.exists(x): say.append('LINKS ALONE')
        elif not os.path.exists(x): say.append('LINK FAIL')
        else:
            q=subprocess.run([V.WINE,x],capture_output=True,text=True,errors='replace',env=env,timeout=90)
            if q.returncode or pat not in q.stdout: say.append('FAIL %d %s'%(q.returncode,q.stdout[-200:]))
    if say: bad+=1; print(r,say,flush=True)
print(sys.argv[1],len(R),'tests',bad,'bad'); subprocess.run(['rm','-rf',P])
