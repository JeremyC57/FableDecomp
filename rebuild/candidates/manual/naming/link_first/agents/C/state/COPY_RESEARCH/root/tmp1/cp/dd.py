"""dd.py ROW .. : diff of a draft against the row's source"""
import sys,subprocess,os
sys.path.insert(0,os.environ['S']+'/lanes/CB1/t');a=sys.argv[1:];sys.argv=['x'];import lib
for r in a:
    print('=====',r,lib.src(r));print(subprocess.run(['diff','-U0',os.environ['W']+'/'+lib.src(r),os.environ['S']+'/tmp1/cp/out/drafts/%s.cpp'%r],capture_output=True,text=True).stdout[:3800])
