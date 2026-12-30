from pairs import *
kw=set('if for while switch return sizeof defined catch CHECK'.split())
def kind(t):
    """'own' = includes a row source; 'link?' = no body in the test for a function it calls or declares without body from the row's class; else 'model'"""
    if re.search(r'#\s*include\s+"[^"]*(?:src/compiled/[^"]*|[0-9a-f]{8})\.cpp"',t):return 'own'
    c=re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"','',t,flags=re.S)
    decl=set(m[1] for m in re.finditer(r'\b(\w+)\s*\([^(){};]*(?:\([^()]*\)[^(){};]*)*\)\s*(?:const)?\s*;',c))
    body=set(m[1] for m in re.finditer(r'~?\b(\w+)\s*\([^{};]*\)\s*(?:const)?\s*(?::[^{};]*)?\{',c))|kw
    ext=set(m[1] for m in re.finditer(r'\bextern\b[^;{}]*?\b(\w+)\s*\([^;{}]*\)\s*;',c))-body
    dm=set(m[1] for m in re.finditer(r'(?m)^\s*(?:virtual\s+|static\s+)?(?:[\w:<>,*& ]+\s+[*&]?)(?:__\w+\s+)?(\w+)\s*\([^;{}=]*\)\s*(?:const)?\s*;',c))-body
    return 'link?' if ext|dm else 'model'
if __name__=='__main__':
    T={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'lanes/CD2/n1/TEST_KINDS.tsv')}
    c=C.Counter()
    for a,q in T.items():
        t=text('C_NSOUND_1',TX[a]) if a in TX else None
        if t:c[q[1],kind(t)]+=1
    print(c)
    c=C.Counter(kind(rd(H+f)) for f in list(TX.values())[::40]);print('sample of HEAD tests',c)
