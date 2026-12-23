import os,re,sys
exec(open(os.environ['L']+'/gsd/w1.py').read().split("put('00774100'")[0])
P0=g; g=lambda a:os.environ['L']+'/view/draft/%s.cpp'%a
import glob
head=lambda a:subprocess.run(['git','show','HEAD:'+glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]],capture_output=True,text=True).stdout
