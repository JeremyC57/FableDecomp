import os,struct,sys
exec(open(os.environ['L']+'/v12/al/homes.py').read().split('def show')[0])
X=[int(a,16) for a in sys.argv[1:]]; r={x:[] for x in X}
for i in range(len(T)-5):
    if T[i] in(0xe8,0xe9):
        t=B+i+5+struct.unpack_from('<i',T,i+1)[0]
        if t in r: r[t].append(('call' if T[i]==0xe8 else 'jmp',hex(B+i)))
for x in X:
    w=struct.pack('<I',x); p=-1; l=[]
    while 1:
        p=d.find(w,p+1)
        if p<0: break
        l.append(hex(p))
    print(hex(x),len(r[x]),r[x][:6],'words',l[:5])
