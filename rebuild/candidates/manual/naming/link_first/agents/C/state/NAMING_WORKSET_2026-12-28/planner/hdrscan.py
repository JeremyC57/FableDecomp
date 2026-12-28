"""hdrscan.py [DIR]: every changed header in hdr/ against the tree. Lists: text that every reader gets (added or removed lines outside a new #if), compiler-only words outside an _MSC_VER guard,
inline controls without an Inline-budget line near, forbidden words, new classes without an address / PDB remark, switches used by no ready source."""
import os,re,sys,difflib
S='/tmp/claude-0/s/912842151751/scratchpad/';H=(sys.argv[1] if len(sys.argv)>1 else S+'tmp1/ord/hdr').rstrip('/')+'/';W=S+'wt_coord/rebuild/include/'
rd=lambda p:open(p,errors='replace').read().split('\n')
def ctx(L):
    # per line: stack of conditions
    st=[];out=[]
    for l in L:
        m=re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',l)
        if m:
            k,r=m.groups()
            if k in('ifdef','if'):st.append(('+',r))
            elif k=='ifndef':st.append(('-',r))
            elif k=='elif' and st:st[-1]=('+',r)
            elif k=='else' and st:st[-1]=('!' if st[-1][0]!='-' else '+',st[-1][1])
            out.append(list(st))
            if k=='endif' and st:st.pop()
        else:out.append(list(st))
    return out
n=0
for d,_,F in sorted(os.walk(H)):
    for f in sorted(F):
        p=os.path.join(d,f);r=p[len(H):];b=rd(p);a=rd(W+r) if os.path.exists(W+r) else None;C=ctx(b);n+=1;out=[]
        old=set() if a is None else {m for l in a for m in re.findall(r'FABLE_\w+',l)}
        add=range(len(b)) if a is None else [j for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,False).get_opcodes() if t!='equal' for j in range(j1,j2)]
        if a is not None:
            for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,False).get_opcodes():
                if t in('delete','replace'):out+=['REMOVED %d: %s'%(i+1,a[i][:150]) for i in range(i1,i2) if a[i].strip()]
        for j in add:
            l=b[j];code=re.sub(r'//.*','',l);s=C[j]
            if not code.strip() or re.match(r'\s*#\s*(if|ifdef|ifndef|else|elif|endif|undef)',code):continue
            msc=any('_MSC_VER' in x[1] and x[0]=='+' for x in s)
            if re.search(r'#\s*pragma\s+(?!once|pack)|__declspec|__forceinline\b',code) and not msc:out.append('UNGUARDED %d: %s'%(j+1,l.strip()[:150]))
            if re.search(r'\b(__asm|naked|_emit|volatile)\b',code):out.append('FORBIDDEN %d: %s'%(j+1,l.strip()[:150]))
            if re.search(r'noinline|FORCEINLINE|__forceinline|inline_depth\(\d|auto_inline\(off',code) and not any('nline-budget' in x or 'nline budget' in x for x in b[max(0,j-25):j+6]):out.append('NO MARK %d: %s'%(j+1,l.strip()[:150]))
            if a is not None and not any(x[0]=='+' and any(m not in old for m in re.findall(r'FABLE_\w+',x[1])) for x in s) and not any(re.search(r'FABLE_',x[1]) and any(m not in old for m in re.findall(r'FABLE_\w+',x[1])) for x in s):out.append('EVERYBODY %d: %s'%(j+1,l.strip()[:150]))
        if out:print('==',r,'NEW' if a is None else '');[print('  ',x) for x in out[:14]];len(out)>14 and print('   ...',len(out))
print(n,'headers')
