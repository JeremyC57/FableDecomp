# hsw.py CLASS.. : for each shared header (HEAD of wt_cb2_g): the branches with a real class (#if line, class line) and the constructor / destructor lines in them
import sys,os,re
for c in sys.argv[1:]:
    t=os.popen('git -C /tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g show HEAD:rebuild/include/engine/%s.h 2>/dev/null'%c).read()
    if not t: print('##',c,'NO HEADER'); continue
    print('##',c); st=[]; cur=None
    for l in t.split('\n'):
        s=l.strip()
        if re.match(r'#\s*if',s): st.append(re.sub(r'\s*//.*','',s).replace('FABLE_RETAIL_','~'))
        elif re.match(r'#\s*else',s): st[-1]='!('+st[-1]+')'
        elif re.match(r'#\s*endif',s): st.pop()
        m=re.match(r'(class|struct) %s\b(.*)'%c,s)
        if m and ':' in m[2]: cur=1; print('  CLASS',m[2][:80],'|',' & '.join(st[1:]))
        elif m and not s.endswith(';'): cur=0
        elif cur and re.search(r'(?<!\w)~?%s\('%c,s): print('     ',re.sub(r'\s+//.*','',s)[:170],'|',' & '.join(st[1:])[-120:])
        elif cur and re.search(r'\+0x\w+',s) and '(' not in s.split('//')[0]: print('      M',s[:110])
        elif cur and s.startswith('CIntelligentPointer'): print('      M',s[:90])
