import re,sys,collections
# fwcond2.py fwa.txt : condensed semantic listing of a FableWin Debug script Main
L=open(sys.argv[1]).read().split('\n')
jt=collections.Counter(re.search(r'jmp (0x[0-9a-f]+)',l).group(1) for l in L if re.search(r' jmp 0x',l))
END=jt.most_common(1)[0][0]
pre=END[:5]
out=[];skip=False
for l in L:
    if 'Return@TRetVoid' in l: skip=True; out.append(l[:9]+'[T-return]'); continue
    if skip:
        if ('jmp '+END) in l: skip=False
        continue
    out.append(l)
o=[]
for l in out:
    a=l[9:]
    if 'ebp - 4]' in a: continue
    keep = ';' in l or 'T-return' in l or re.match(r'(j\w+|cmp|fld|fstp|fcomp|fmul|fadd|fsub|fdiv|fild|set\w+|ret)',a) or re.match(r'mov (byte|dword) ptr \[e\w\w [+-] 0x[0-9a-f]+\], (0x)?[0-9a-f]+$',a) or re.match(r'push (0x[0-9a-f]+|-?\d+)$',a) or (re.match(r'(or|and|add|sub) .*(0x)?[0-9a-f]+$',a) and 'ebp' in a) or re.match(r'xor e\wx, e\wx',a) or re.match(r'mov (al|cl|dl|e\wx), (byte|dword) ptr \[e[abcd]x \+ 0x[0-9a-f]+\]$',a) or re.match(r'mov (byte|dword) ptr \[e[abcd]x \+ 0x[0-9a-f]+\], (al|cl|dl|e\wx)$',a) or re.match(r'(inc|dec|add|sub) ',a) and 'esp' not in a or (re.search(r'\[e[abcds][xi] \+ (e\wx\*\d \+ )?0x[0-9a-f]+\]',a) and not a.startswith('lea'))  or re.search(r'\[e[abcd]x \+ e[abcd]x',a)
    if not keep: continue
    if re.match(r'add e\wx, 8$',a) or re.match(r'mov e\wx, dword ptr \[e\wx \+ 4\]$',a): continue
    a=a.replace('??0CCharString@@QAE@PBDJ@Z','CCharString(sz)').replace('??1CCharString@@QAE@XZ','~CCharString').replace('?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ','T?')
    a=re.sub(r'call (0x[0-9a-f]+|e\wx)\s+; ','CALL ',a); a=re.sub(r'slot\+0x[0-9a-f]+ ','',a); a=re.sub(r'@@.*','',a) if 'CALL ?' in a else a
    a=a.replace(pre,'')
    if re.match(r'mov e\wx, dword ptr \[e\wx \+ 0x[0-9a-f]+\]$',a) and o and False: continue
    o.append(l[4:8]+' '+a)
# drop vtable slot loads immediately before CALL G.
r=[]
for i,l in enumerate(o):
    if i+1<len(o) and re.search(r'mov e\wx, dword ptr \[e\wx \+ 0x[0-9a-f]+\]$',l) and 'CALL G.' in o[i+1]: continue
    r.append(l)
print('\n'.join(r))
