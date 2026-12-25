# relval.py OBJ ROW SUBSTR: address that Fable.exe has in the row's own function for each relocation whose name contains SUBSTR
import sys,os,struct; sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns,=struct.unpack_from('<H',E,pe+6); so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; SEC=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]
def ex(v,n):
    v-=0x400000
    for vs,va,rs,ro in SEC:
        if va<=v<va+max(vs,rs): return E[ro+v-va:ro+v-va+n]
own={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
s,y=DC.read(sys.argv[1]); a=int(sys.argv[2],16)
if len(sys.argv)>4: own[sys.argv[2]]=sys.argv[4]
for k,i in DC._key(s).items():
    if k[2]==own.get(sys.argv[2]):
        for o,j,t in s[i]['rel']:
            if sys.argv[3] in y[j]['name']:
                w=struct.unpack('<I',ex(a+o,4))[0]; w=(w+a+o+4)&0xffffffff if t==0x14 else w; print(hex(a+o),y[j]['name'],hex(w),ex(w,8))
