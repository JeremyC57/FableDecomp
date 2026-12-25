# xrefs.py ADDR...: calls, jumps and words in Fable.exe that hold ADDR
import struct,sys
E=open('/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
for t in [int(x,16) for x in sys.argv[1:]]:
    o=[]
    for op,n in((b'\xe8','call'),(b'\xe9','jmp')):
        i=E.find(op,0x1000)
        while 0<=i<0xe60000:
            if struct.unpack_from('<i',E,i+1)[0]+i+5+0x400000==t: o.append(n+' %x'%(i+0x400000))
            i=E.find(op,i+1)
    i=E.find(struct.pack('<I',t))
    while i>=0: o.append('word %x'%(i+0x400000)); i=E.find(struct.pack('<I',t),i+1)
    print('%x'%t,o)
