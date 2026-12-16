import sys,re
t=open(sys.argv[1],encoding='utf-8',errors='replace').read()
t=re.sub(r'^\s*//[^\n]*\n','',t,flags=re.M)
i=t.find('namespace std {'); d=0; j=i
for k in range(i,len(t)):
    if t[k]=='{': d+=1
    elif t[k]=='}':
        d-=1
        if d==0: j=k; break
print(t[:i].rstrip()); print('--- std block %d lines ---'%t[i:j].count('\n')); print(t[j+1:].strip()[-int(sys.argv[2]) if len(sys.argv)>2 else -600:])
