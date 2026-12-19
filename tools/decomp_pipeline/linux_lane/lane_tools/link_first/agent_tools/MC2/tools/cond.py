import sys,re
L=[l.rstrip('\n') for l in open(sys.argv[1])]
out=[];i=0
while i<len(L):
    l=L[i]
    if 'IsActiveThreadTerminating' in l and i+2<len(L) and 'test al, al' in L[i+1] and L[i+2].split()[1] in('jne','je'):
        if out and out[-1].endswith('mov ecx, esi'): out.pop()
        out.append(l[:9]+'T '+L[i+2].split()[1]+' '+L[i+2].split()[2]); i+=3; continue
    if re.search(r'mov e.x, dword ptr \[esi \+ 4\]$',l) and i+2<len(L) and 'call dword ptr' in L[i+2] and 'mov e' in L[i+1]:
        m=re.search(r'slot (\S+)',L[i+2]); out.append(l[:9]+'G.'+(m.group(1).split('::')[-1] if m else L[i+2][9:])); i+=3; continue
    l=re.sub(r'\?\?0CCharString@@QAE@PBDJ@Z','CStr',l); l=re.sub(r'\?\?1CCharString@@QAE@XZ','~CStr',l)
    out.append(l[:110]); i+=1
print('\n'.join(out))
