"""lintadd.py PATCH : added lines that need a look: asm, volatile, FORCEINLINE new, reinterpret casts, new local classes with pads, made-up words, wrong addresses in comments"""
import sys,re
f=''; seen={}
for l in open(sys.argv[1],errors='replace'):
    if l.startswith('+++'): f=l.strip()[-14:-4]; continue
    if l[:1]=='-' and l[:3]!='---': seen.setdefault(f,set()).add(re.sub(r'\s+',' ',l[1:]).strip())
for l in open(sys.argv[1],errors='replace'):
    if l.startswith('+++'): f=l.strip()[-14:-4]; continue
    if l[:1]!='+': continue
    t=l[1:].rstrip('\n'); c=t.split('//')[0]
    if re.sub(r'\s+',' ',t).strip() in seen.get(f,()): continue
    k=[n for n,r in (('ASM',r'__asm|naked|_emit'),('VOL',r'\bvolatile\b'),('FI',r'FORCEINLINE|__forceinline'),('INTR',r'pragma (function|intrinsic)|inline_depth|auto_inline'),('CAST',r'\*\s*\(\s*(const )?[\w:<>, ]+\s*\*+\s*\)|reinterpret_cast|\(\([\w:<> ]+\s*\*\)'),('CLASS',r'^\s*(class|struct)\s+\w+\s*(:[^:].*)?\{?\s*$|^\s*(class|struct)\s+\w+.*\{'),('ODD',r'Unproven|stand.in|scratch|/tmp|_00[0-9a-f]{6}\b')) if re.search(r,c if n not in('ODD',) else t)]
    if k: print(f,','.join(k),'|',t.strip()[:200])
