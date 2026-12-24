"""slots.py CMPDIR KIT: wrong table slots per row at HEAD (landed names) and in the kit (with its names)"""
import os,sys,subprocess,re
O,K=sys.argv[1:]; k=os.environ['KITS']+'/'+K; LT=os.environ['LT']
def g(o,x):
    e=dict(os.environ); 
    if x: e['VTG_EXTRA']=k+'/SELF_SYMBOLS.tsv'
    r=subprocess.run(['python3',LT+'/coordinator/vtgate2.py',o],capture_output=True,text=True,env=e).stdout
    return len(re.findall(r'(?m)^\s+\d+ BAD ',r)),len(re.findall(r'(?m) retail [0-9a-f]{8} slots',r)),len(re.findall('ambiguous|not found',r))
T=[0]*4
for a in open(k+'/rows.txt').read().split():
    h=g('%s/%s.head.obj'%(O,a),0); n=g('%s/%s.new.obj'%(O,a),1); print(a,'HEAD bad %d tables %d unfound %d | kit bad %d tables %d unfound %d'%(h+n)); T[0]+=h[0];T[1]+=h[2];T[2]+=n[0];T[3]+=n[2]
print('TOTAL head bad %d unfound %d, kit bad %d unfound %d'%tuple(T))
