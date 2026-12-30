"""wrongclass.py HDR.. : for each `#ifdef .._ONE` block with a member declaration: the class whose braces it stands in (qualified), and the class the switch names. Prints blocks where they differ."""
import re,sys
def mask(t): return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"',lambda m:re.sub(r'[^\n]',' ',m[0]),t,flags=re.S)
bad=n=0
for p in sys.argv[1:]:
    t=open(p,encoding='latin1').read().replace('\r\n','\n'); x=mask(t)
    ev=[(m.start(),'sw',m[1]) for m in re.finditer(r'(?m)^[ \t]*#[ \t]*ifn?def[ \t]+(FABLE_RETAIL_\w+_ONE)\b',x)]
    st=[]; i=0; S={a:(b,c) for a,b,c in ev}; decl=''; last=0
    for i,ch in enumerate(x):
        if i in S:
            sw=S[i][1]; e=x.index('#endif',i); body=x[x.index('\n',i):e]; cls=[c for c in st if c and c!='{']; own='::'.join(cls)
            if '(' in body and re.search(r'\w[\w:<>,&* ]*\([^)]*\)[^;{]*[;{]',body) or re.search(r'~?\w+\(',body):
                n+=1; name=sw[13:-4]; q=re.sub(r'\W+','_',own).upper().strip('_')
                want=[re.sub(r'\W+','_','::'.join(cls[k:])).upper().strip('_') for k in range(len(cls))]
                ok=any(name.startswith(w+'_') or name==w for w in want[:1]) or any(name.startswith(w+'_') and '::'.join(cls[k:]).count('::')==own.count('::')-k for k,w in enumerate(want)) and True
                full=want[0] if want else ''; tail=re.sub('_','',name)
                print('ok   ' if full and re.sub('_','',name).startswith(re.sub('_','',full)) else 'CHECK',p.split('/')[-1],x.count('\n',0,i)+1,'in',own or '-','switch',name)
        if ch=='{':
            h=x[max(0,x.rfind(';',0,i),x.rfind('}',0,i),x.rfind('{',0,i))+1:i]; h=re.sub(r'(?m)^[ \t]*#.*$','',h)
            m=re.search(r'\b(class|struct|namespace|union)\s+((?:\w+::)*\w+)?[^();]*$',h); st.append(m[2] if m and m[2] else '{')
        elif ch=='}' and st: st.pop()
print('blocks',n)
