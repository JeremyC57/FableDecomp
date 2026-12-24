# refs.py OBJ [SUBSTR]: every code/data section (not debug) of the object: name, size, pick-any?, referenced names
import sys,os
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
s,y=DC.read(sys.argv[1])
for k,i in DC._key(s).items():
    if k[1].startswith('.debug') or (len(sys.argv)>2 and sys.argv[2] not in str(k[2])): continue
    print(k[1],k[2],s[i]['size'],s[i].get('sel')); [print('     ',hex(o),y[j]['name']) for o,j,t in s[i]['rel']]
