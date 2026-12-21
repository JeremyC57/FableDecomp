import re, os
def strip_comments(t):
    def rep(m):
        s=m.group(0)
        return ' ' if s.startswith('/') else s
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',rep,t,flags=re.S)
def decls_only(text):
    """top-level chunks: keep directives and anything ending in ';' (declarations / type definitions); drop function bodies; recurse namespaces"""
    t=strip_comments(text); out=[]; i=0; n=len(t)
    def chunk(t,i,n):
        res=[]
        while i<n:
            # skip ws
            while i<n and t[i] in ' \t\r\n': i+=1
            if i>=n: break
            if t[i]=='#':
                j=i
                while True:
                    k=t.find('\n',j)
                    if k<0: k=n; break
                    if t[k-1]=='\\' : j=k+1; continue
                    break
                res.append(t[i:k]); i=k+1; continue
            if t[i]=='}': return res,i+1
            # read to ';' at depth 0 or matching '}' of a body
            j=i; dep=0; body=False
            while j<n:
                ch=t[j]
                if ch=='{':
                    if dep==0:
                        head=t[i:j]
                        if re.match(r'\s*(namespace\b[^;{(]*|extern\s+"C"\s*)$',' '+head.replace('"C"','"C"')) or re.match(r'^\s*namespace\b[^;{(]*$',head) or re.match(r'^\s*extern\s*"C"\s*$',text_at(text,t,i,j)):
                            inner,j2=chunk(t,j+1,n)
                            if inner: res.append(head+'{\n'+'\n'.join(inner)+'\n}')
                            i=j2; j=None; break
                    dep+=1
                elif ch=='}':
                    dep-=1
                    if dep==0:
                        # body closed: function definition unless followed by ';' or declarator
                        k=j+1
                        while k<n and t[k] in ' \t\r\n': k+=1
                        head=t[i:t.find('{',i)]
                        is_type=re.match(r'^\s*(template\s*<.*>\s*)?(typedef\s+)?(struct|class|union|enum)\b',head,re.S) and '(' not in re.sub(r'<[^<>]*>','',re.sub(r'__declspec\([^)]*\)','',head)).split(':')[0]
                        if is_type:
                            e=t.find(';',j)
                            res.append(t[i:e+1]); i=e+1; j=None; break
                        if k<n and t[k]==';' and '=' in head:   # initializer
                            res.append(t[i:k+1]); i=k+1; j=None; break
                        if not os.environ.get('TINST_PURE') and (re.match(r'^\s*template\s*<',head) or re.search(r'\b(inline|__inline|__forceinline)\b',head)):
                            res.append(t[i:j+1])   # template / inline definition: emits nothing unless used
                        i=j+1; j=None; break   # function body dropped
                elif ch==';' and dep==0:
                    s=t[i:j+1]
                    if not re.match(r'^\s*template\s+[^<\s]',s): res.append(s)
                    i=j+1; j=None; break
                j+=1
            if j is not None: break
        return res,n
    def text_at(text,t,i,j): return t[i:j]
    res,_=chunk(t,0,n)
    return '\n'.join(res)+'\n'

