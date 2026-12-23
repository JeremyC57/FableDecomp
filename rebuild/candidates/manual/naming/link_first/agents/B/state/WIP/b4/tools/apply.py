import subprocess,sys,os
K='/opt/fable_lane/p9_b4/k10/'; ls=subprocess.run(['git','ls-files','rebuild/src/compiled','rebuild/tests'],capture_output=True,text=True).stdout.split('\n')
def put(p,f):
    crlf=b'\r\n' in open(p,'rb').read(); s=open(f).read().replace('\r\n','\n'); open(p,'w',newline='').write(s.replace('\n','\r\n') if crlf else s)
for a in open(sys.argv[1]).read().split():
    put([x for x in ls if x.endswith('_%s.cpp'%a)][0],K+'src/%s.cpp'%a)
    if os.path.exists(K+'tst/%s.cpp'%a): put([x for x in ls if x.endswith('_%s_test.cpp'%a)][0],K+'tst/%s.cpp'%a)
