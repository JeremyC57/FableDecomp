"""hand20.py: 20 random copies: Fable.exe at the function's address, the landed row's object and the copy side by side (for reading by eye)"""
import random,pickle,os,subprocess,sys,difflib; import batch as B
L=pickle.load(open(B.H+'work/final.pkl','rb')); random.seed(int(sys.argv[1]) if len(sys.argv)>1 else 1223)
P=[d for d in L if d['method'] not in('for_c',) and d['row_addr'] and len(B.D[d['n']][d['ob']][0])<170]
def dis(b):
    open('/tmp/rs4h.bin','wb').write(b); o=subprocess.run(['objdump','-D','-b','binary','-mi386','-Mintel','--no-show-raw-insn','/tmp/rs4h.bin'],capture_output=True,text=True).stdout.split('\n')[7:]
    return [' '.join(x.split(':',1)[1].split()) for x in o if ':' in x]
for i,d in enumerate(random.sample(P,20)):
    h=B.D[d['n']][d['home']]; c=B.D[d['n']][d['ob']]; r=bytearray(B.retail(int(d['row_addr'],16),len(h[0])))
    for t in h[1]: r[t[0]:t[0]+4]=h[0][t[0]:t[0]+4]
    print('\n== %d %s at %s copy in %s\n   says: %s | %s | %s/%s | exe=row: %s'%(i+1,B.U.get(d['n'],d['n'])[:140],d['row_addr'],d['ob'],d['beh'],d['cause'][:110],d['group'],d['method'],bytes(r)==h[0]))
    x,y=dis(h[0]),dis(c[0]); print('\n'.join('      '+q for q in list(difflib.unified_diff(x,y,lineterm='',n=0))[2:28] if q[:2]!='@@')); print('      calls row:',d['home_calls'],'copy:',d['copy_calls'],'|',d['emu'][3][:120])
