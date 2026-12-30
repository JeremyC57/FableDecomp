"""hdrclass.py STAGE : for every `#ifdef .._ONE` block in the stage's headers the class it stands in (brace scan of the text; preprocessor lines skipped, so both arms of an #if count)"""
import re,sys,glob
for h in sorted(glob.glob(sys.argv[1]+'/rebuild/include/**/*.h',recursive=True)):
    t=open(h,encoding='latin1').read().replace('\r\n','\n'); c=re.sub(r'/\*.*?\*/|//[^\n]*',lambda m:re.sub(r'[^\n]',' ',m[0]),t,flags=re.S); c=re.sub(r'"(\\.|[^"\n])*"',lambda m:'"'+' '*(len(m[0])-2)+'"',c); st=[]; buf=''; n=0
    for l,o in zip(c.split('\n'),t.split('\n')):
        m=re.match(r'\s*#\s*ifn?def\s+(\w+_ONE)\b',l)
        if m: print(h.split('/')[-1],m[1],' > '.join(x for x in st if x),sep='\t')
        if l.lstrip().startswith('#'): continue
        for ch in l+'\n':
            if ch=='{':
                k=re.search(r'(?:class|struct|namespace)\s+(?:\w+\s+)*?([\w:]+(?:\s*<[^;{}]*>)?)\s*(?:final)?\s*(?::(?!:)[^;{}]*)?$',buf.strip(),re.S); st.append(k[1] if k and '(' not in buf.split(k[0])[0][-1:] else ''); buf=''
            elif ch=='}': st and st.pop(); buf=''
            elif ch==';': buf=''
            else: buf+=ch
