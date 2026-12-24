"""thinrows.py UNITROW SPECFILE : writes thin rows. SPECFILE: ADDR|leaf|comment sentence|bytes-or-extra. Text: comment, Leaf, address line, include of the unit's file."""
import sys,os,subprocess
os.chdir(os.environ['L']+'/t'); fs=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
g=lambda a:[x for x in fs if x.endswith('_'+a+'.cpp')][0]; u=g(sys.argv[1])
for l in open(sys.argv[2]):
    if not l.strip(): continue
    a,leaf,t,e=l.rstrip('\n').split('|'); open(g(a),'w').write('// %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s. %s\n#include "../src/compiled/%s"\n'%(t,leaf,a.upper(),e,u[len('rebuild/src/compiled/'):]))
