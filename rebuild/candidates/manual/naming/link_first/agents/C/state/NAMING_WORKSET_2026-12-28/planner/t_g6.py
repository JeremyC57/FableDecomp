import gen6
from engine import braces
H,CD=gen6.main()
n=0
for f in CD:
    b0=braces(gen6.current(f)[0])
    if b0:
        n+=1
        if n<12:print(f[-12:],b0,[(t,braces(x)) for t,x in CD[f]])
