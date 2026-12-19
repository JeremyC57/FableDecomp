import os,sys,struct
d=open(os.environ['FABLE_EXE'],'rb').read()
for a in sys.argv[1:]:
    v=int(a,16); pat=struct.pack('<I',v); n=0; i=d.find(pat)
    offs=[]
    while i>=0: offs.append(hex(i)); i=d.find(pat,i+1)
    # rel32 call/jmp sites
    calls=[]
    for j in range(len(d)-5):
        pass
    print(a,'abs32 hits(file offsets):',len(offs),offs[:5])
