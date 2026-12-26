# callers.py 0xADDR.. : every E8/E9 in Fable.exe's .text that goes to ADDR, with the row that holds it (needs FABLE_EXE; cwd a tree)
import sys,os,struct,bisect
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
va,rs,rp=struct.unpack_from('<III',d,o+12); t=d[rp:rp+rs]; base=0x400000+va
st=sorted(int(l.split('\t')[0],16) for l in open('rebuild/oracles/self_symbols.tsv') if len(l)>8 and l[8]=='\t')
W={int(a,16) for a in sys.argv[1:]}
for i in range(len(t)-5):
    if t[i] in (0xe8,0xe9):
        x=base+i+5+struct.unpack_from('<i',t,i+1)[0]
        if x in W: print('%08x %s at %08x row %08x'%(x,'call' if t[i]==0xe8 else 'jmp',base+i,st[bisect.bisect_right(st,base+i)-1]))
