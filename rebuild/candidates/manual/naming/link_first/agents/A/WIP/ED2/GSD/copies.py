import os,sys
sys.path.insert(0,os.environ['KEEP']); X=sys.argv[1:]; sys.argv[1:]=[]
import lostcopies as LC
for x in X:
    print('--',x)
    for k,v in LC.allc(x).items(): print('  %08x %-5s %s'%(v[0],'ok' if v[1]=='SAME' else 'WRONG',k[:110]))
