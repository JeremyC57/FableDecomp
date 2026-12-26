# C_ATMOS_1 ends two headers: `delete` lines in FILES.tsv (form: kit C_LHNET_2). Searched again here: no file of the tree with the kit in it may include one, but for the first through the second
python3 - "$KITS/${N:?}" "$W" <<'P'
import hashlib,os,re,subprocess,sys
K,W=sys.argv[1:3]; H=['rebuild/include/libpk/CConstraintRepeat_00c38470.h','rebuild/include/libpk/CEventScript.h']; p=K+'/FILES.tsv'; t=open(p).read().rstrip('\n').split('\n')
staged={l.split('\t')[0] for l in t[1:]}; pat=re.compile(r'^[ \t]*#[ \t]*include[^\n]*(?:CConstraintRepeat_00c38470|CEventScript)\.h',re.M); bad=[]
for r in subprocess.run(['git','-C',W,'grep','-lE',r'(CConstraintRepeat_00c38470|CEventScript)\.h','HEAD','--','rebuild/src','rebuild/tests','rebuild/include'],capture_output=True,text=True).stdout.split():
    f=r.split(':',1)[1]
    if f in H or f in staged: continue
    if pat.search(subprocess.run(['git','-C',W,'show','HEAD:'+f],capture_output=True).stdout.decode('latin-1')): bad.append(f)
for d,_,fs in os.walk(K+'/stage'):
    for f in fs:
        if pat.search(open(d+'/'+f,encoding='latin-1').read()): bad.append('stage '+f)
if bad: print('DELETE STOP: still included by',bad); sys.exit(1)
for h in H:
    if h in staged: sys.exit('DELETE STOP: staged '+h)
    t.append('\t'.join([h,'-','0','-','delete',hashlib.sha1(subprocess.run(['git','-C',W,'show','HEAD:'+h],capture_output=True).stdout).hexdigest()]))
open(p,'w').write('\n'.join(t)+'\n'); print('delete lines',len(H))
P
