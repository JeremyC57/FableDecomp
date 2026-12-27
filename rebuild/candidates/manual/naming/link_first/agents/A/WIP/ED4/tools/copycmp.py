"""copycmp.py NAME OBJ OBJ.. : is the function NAME the same (bytes and relocation names) in every object"""
import sys,subprocess,re
def f(o,n):
    t=subprocess.run(['objdump','-dr','-M','intel',o],capture_output=True,text=True).stdout; i=t.find('<'+n+'>:')
    if i<0: return None
    t=t[t.index('\n',i):]; j=t.find('\n\n'); return re.sub(r'\?A0x[0-9a-f]{8}','A0x',t if j<0 else t[:j]).strip()
a=f(sys.argv[2],sys.argv[1])
for o in sys.argv[2:]: print(o.split('/')[-1], 'none' if f(o,sys.argv[1]) is None else 'IDENTICAL' if f(o,sys.argv[1])==a else 'DIFFERENT')
