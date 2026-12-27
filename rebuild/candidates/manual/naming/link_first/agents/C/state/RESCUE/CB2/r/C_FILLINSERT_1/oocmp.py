import sys,re,subprocess,os
L=os.environ['L']
def d(o,r):
    t=subprocess.run(['python3',L+'/tools/objdis.py',o,r],capture_output=True,text=True,stdin=subprocess.DEVNULL).stdout
    return t
a,b=d(sys.argv[1],sys.argv[3]),d(sys.argv[2],sys.argv[3]); print(sys.argv[1:], 'SAME CODE' if a==b else 'DIFFERENT', len(a.split('\n')))
