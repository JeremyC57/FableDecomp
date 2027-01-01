"""two.py OBJ SYMPART ADDR LEN : differing lines of Fable.exe's function and the object's (calls by address v name, offsets left out)"""
import subprocess,sys,re,difflib,os
o=subprocess.run(['python3',os.environ['S']+'/keep/ED6/UI/pair.py']+sys.argv[1:5],capture_output=True,text=True).stdout.split('\n')
a,b=[x.split(' ; ') for x in (o[1],o[3])]; print(o[0],o[2][:90])
def n(x):
    x=re.sub(r'^\+\w+ ','',x); x=re.sub(r'call .*','call',x); x=re.sub(r'^(j\w+) .*',r'\1',x); x=re.sub(r'\{.*?\}','',x); return re.sub(r'0x[0-9a-f]{6,8}','G',re.sub(r'\[0\]|push 0 $','G',x))
A,B=[n(x) for x in a],[n(x) for x in b]; c=0
for g,i,j,p,q in difflib.SequenceMatcher(None,A,B,autojunk=False).get_opcodes():
    if g!='equal':
        c+=1
        if c<int(sys.argv[5] if len(sys.argv)>5 else 14): print('--',' ; '.join(a[max(0,i-2):j+1])[:420]); print('++',' ; '.join(b[max(0,p-2):q+1])[:420])
print(c,'places')
