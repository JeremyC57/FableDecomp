import sys,glob
P={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}
for a in open(sys.argv[1]).read().split():
    t=open(P[a],encoding='utf-8',newline='').read(); L=t.split('\n'); i=0; blk=False
    while True:
        s=L[i].strip()
        if blk:
            if '*/' in s: blk=False
        elif s.startswith('/*'): blk='*/' not in s
        elif s and not s.startswith('//'): break
        i+=1
    n=int(a,16)%16
    if a=='00cd2395': L=[x.replace('29 bytes (speed TU): the first','29 bytes: the first') for x in L]
    if a in('004dfbc6','005bc0c6') and '// Flags: /Os' in L: L.remove('// Flags: /Os'); i-=1
    if a=='005f8578': assert L[1]=='// Leaf: ??0?$pair'; L[1]='// Leaf: ??0?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@QAE@ABU01@@Z'
    L[i:i]=['// Size mode: 0x%s is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).'%a.upper(),'#pragma optimize("s", on)']
    open(P[a],'w',encoding='utf-8',newline='').write('\n'.join(L))
