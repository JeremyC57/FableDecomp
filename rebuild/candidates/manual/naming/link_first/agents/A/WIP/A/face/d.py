import sys,os,capstone,struct
S=os.environ['S']; D=sys.argv[1]; sys.argv=['x']; src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nimport re')])
E_=open(os.environ['FABLE_EXE'],'rb').read()
def rd(va,n): r=va-0x400000; return E_[r:r+n]
A,B=funcs(D+"/a.obj"),funcs(D+"/"+os.environ["V"]+".obj")
for n in sorted(set(A)|set(B)):
    a,b=A.get(n),B.get(n); print(n[:90], 'A',a and (a[0],len(a[1])),'B',b and (b[0],len(b[1])), 'same' if a and b and a[1]==b[1] and a[2]==b[2] else '')
for n in B:
    if 'PaintSegment' in n:
        va=0xac8170 if 'PaintSegment@' in n else 0xac8540; c=bytearray(B[n][1]); r=bytearray(rd(va,len(c)))
        for o,_ in B[n][2]: c[o:o+4]=r[o:o+4]=b'\0'*4
        print(hex(va),'bytes equal to Fable.exe',c==r,[x for x in B[n][2] if 'List_base' in x[1]],'A:',[x for x in A[n][2] if 'List_base' in x[1]])
