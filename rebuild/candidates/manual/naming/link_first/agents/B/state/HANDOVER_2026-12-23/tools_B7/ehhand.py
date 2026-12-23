# ehhand.py KDIR : HAND.tsv + KIT.tsv lines for the __ehhandler$ name of every row with a renamed self and an EH frame (retail 6A FF 68 imm32: target = the handler thunk)
import sys,struct,os
K=sys.argv[1]+'/'; E=open(os.environ.get('FABLE_EXE','/opt/fable_retail/Fable.exe'),'rb').read(); n=0
H=[l for l in open(K+'HAND.tsv').read().splitlines() if '__ehhandler$' not in l]; T=[l for l in open(K+'KIT.tsv').read().splitlines() if '__ehhandler$' not in l]
for l in list(H[1:]):
    a,o,w,t=l.split('\t')[:4]
    if a!=t or o==w: continue
    b=E[int(a,16)-0x400000:][:32]; i=b.find(b'\x6a\xff\x68')   # the prologue may be interleaved (0x00C196A0)
    if i<0 or b'\x64\xa1\0\0\0\0' not in b: continue
    h='%08x'%struct.unpack('<I',b[i+3:i+7])[0]; H.append('%s\t__ehhandler$%s\t__ehhandler$%s\t%s'%(a,o,w,h)); T.append('%s\tB7\tbinder\tbinder\thand_port\t__ehhandler$%s\t%s\t'%(h,w,a)); n+=1
open(K+'HAND.tsv','w').write('\n'.join(H)+'\n'); open(K+'KIT.tsv','w').write('\n'.join(T)+'\n'); print('ehhandler lines',n)
