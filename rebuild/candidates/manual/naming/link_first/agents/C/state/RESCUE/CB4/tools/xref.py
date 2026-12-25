import struct,sys,os,glob
d=open(os.environ.get('FABLE_EXE') or glob.glob('/tmp/claude-0/s/912842151751/scratchpad/dl/game/*/Fable.exe')[0],'rb').read(); base=0x400000
for t in map(lambda x:int(x,16),sys.argv[1:]):
    r=[]
    for op in (b'\xe8',b'\xe9'):
        i=d.find(op,0x1000)
        while i!=-1 and i<0xe00000:
            if len(d)>i+5 and (struct.unpack_from('<i',d,i+1)[0]+i+5+base)&0xffffffff==t: r.append(op.hex()+':'+hex(i+base))
            i=d.find(op,i+1)
    p=struct.pack('<I',t); i=d.find(p)
    while i!=-1: r.append('dd:'+hex(i+base)); i=d.find(p,i+1)
    print(hex(t),*r)
