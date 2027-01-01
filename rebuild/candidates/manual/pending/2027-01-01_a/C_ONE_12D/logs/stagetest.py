"""stagetest.py PART ADDR.. : a changed test (keep/ED6/e/ADDR_test.cpp) of a row that the builder added to the kit goes into the stage and into FILES.tsv (repeatable)"""
import os,sys,glob,hashlib,subprocess
S=os.environ['S']; D=S+'/codex_review/kits/C_ONE_'+sys.argv[1]+'/'; W=S+'/wt_ed2/'; sha=lambda b: hashlib.sha1(b).hexdigest()
for a in sys.argv[2:]:
    d=open(S+'/keep/ED6/e/%s_test.cpp'%a,'rb').read(); g=subprocess.check_output(['git','-C',W,'ls-files','rebuild/tests/*_%s_test.cpp'%a],text=True).split(); assert len(g)==1; r=g[0]
    h=subprocess.check_output(['git','-C',W,'show','HEAD:'+r]); os.makedirs(os.path.dirname(D+'stage/'+r),exist_ok=True); open(D+'stage/'+r,'wb').write(d)
    F=[l for l in open(D+'FILES.tsv') if not l.startswith(r+'\t')]; F.append('\t'.join((r,sha(d),str(d.count(b'\n')+(not d.endswith(b'\n'))),'stage/'+r,'replace',sha(h)))+'\n'); open(D+'FILES.tsv','w').writelines(F); print('staged test',a)
