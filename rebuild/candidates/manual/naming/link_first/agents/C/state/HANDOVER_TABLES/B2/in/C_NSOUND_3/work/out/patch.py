N='SCRATCH/lanes/CD2/n3/'
t=open(N+'unwt.py').read()
def r(a,b):
    global t; assert t.count(a)==1,(a,t.count(a)); t=t.replace(a,b)
r("open(B+'unwrows.txt')","open(sys.argv[1] if len(sys.argv)>1 else B+'unwrows.txt')")
r("o=T/(a+'.obj')","s=B+f'jsrc/{a}.cpp' if os.path.exists(B+f'jsrc/{a}.cpp') else s; o=T/(a+'.obj')")
r("open(W+'/rebuild/tests/'+g('TestSource')).read()","open(B+f'jtests/{a}.cpp' if os.path.exists(B+f'jtests/{a}.cpp') else W+'/rebuild/tests/'+g('TestSource')).read()")
open(N+'unwt.py','w').write(t)
t=open(N+'last.sh').read()
r("(tr ' ' '\\n' < out/unwkeep; cat out/unwrows.keep) > unwrows.txt; source","(tr ' ' '\\n' < out/unwkeep; cat joined.txt) > out/jt.txt; source"); r("python3 unwt.py > unwt.log 2>&1; cp out/unwrows.keep unwrows.txt;","python3 unwt.py out/jt.txt > unwt.log 2>&1;"); r("bash join.sh > join.log 2>&1","bash join.sh > join.log 2>&1; bash exe286.sh > exe286.log 2>&1"); r("bash k1.sh 00c4b270 00c4b300","bash k1.sh 00c4b270 00c4b300 00c11330 00c1ac40 00c16c10")
open(N+'last.sh','w').write(t); print(t)
