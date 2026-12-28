import sys; from plain2 import *
# obj.py OBJ : functions of the predicate family with size, and what differs from the homes
def show(ob):
    E=dict(os.environ,L=B1); h=subprocess.run(['python3',B1+'/t/homes.py',ob],env=E,capture_output=True,text=True).stdout
    F=[(code(k),z) for k,z,_ in order(ob)]; fam=[(c,z) for c,z in F if re.match(r'[GDCXKR][A1-6]$|.*CIsThing|.*Predicate',c)]
    return 'functions %d | '%len(F)+' '.join('%s=%s'%x for x in fam)+' | DIFFERS '+' '.join('%s=%s'%(code(x),y) for x,y in re.findall(r'DIFFERS (\S+).*?(\d+)\)\)\]',h))
if __name__=='__main__':
    for o in sys.argv[1:]: print(os.path.basename(o),show(o))
