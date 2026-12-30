# mktab.py KIT LIST SRCDIR TRY.tsv [EXTRA.tsv ...]: inputs of a pure table kit: rows whose own function is the same, whose class tables are right and that get no new differing copy
import os,sys,shutil,re
L=os.environ['L']; K,LS,SD=sys.argv[1:4]; T={}
for f in sys.argv[4:]:
    for l in open(f):
        c=l.rstrip('\n').split('\t'); T[c[0]]=c
I=f'{L}/in/{K}/'; os.makedirs(I+'src',exist_ok=True); ok=[];no=[]
for r in open(LS).read().split():
    c=T.get(r)
    (ok if c and c[1]=='SAME' and c[2]=='GATE2 OK' and not c[3] else no).append(r)
for f in os.listdir(I+'src'): os.remove(I+'src/'+f)
for r in ok: shutil.copy(f'{SD}/{r}.cpp',I+'src/'+r+'.cpp')
open(I+'rows.txt','w').write('\n'.join(ok)+'\n'); open(I+'MODEL.tsv','w').write('row\n'+'\n'.join(ok)+'\n'); open(I+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'); open(I+'KIT.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); open(I+'nh.tsv','w').write(open(L+'/in/C_TABSWITCH_1/nh.tsv').readline())
open(I+'LEFT_ROWS.txt','w').write('\n'.join(no)+'\n'); print(K,'rows',len(ok),'left',len(no))
