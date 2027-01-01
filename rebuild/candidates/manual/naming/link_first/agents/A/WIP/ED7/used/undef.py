"""undef.py IN OUT REGEX.. : turns the definition whose head matches the regex into a declaration (body and member initialisers go); a template<> head inside is kept"""
import sys,re; p,o=sys.argv[1:3]; t=open(p,newline='',encoding='latin1').read()
for r in sys.argv[3:]:
    m=re.search(r,t,re.M|re.S); assert m,r
    i=t.index('{',m.end()-1 if t[m.end()-1]=='{' else m.end()); h=t[m.start():i]
    d=0; j=i
    while True:
        d+=(t[j]=='{')-(t[j]=='}'); j+=1
        if d==0: break
    h2=re.sub(r'\)\s*(//[^\n]*\n)?\s*:\s*.*$',')',h,flags=re.S) if '::' in h and re.search(r'\)\s*(//[^\n]*\n)?\s*:[^:]',h,re.S) else h.rstrip()
    member='::' in h2.split('(')[0] and not h2.lstrip().startswith('template')
    t=t[:m.start()]+('' if member else h2+';')+t[j:]
open(o,'w',newline='',encoding='latin1').write(t)
