"""texts.py : the texts of the round trip, by name (fixed seed)"""
import random
def texts():
    r=random.Random(20270101); w=[bytes(r.choice(b'abcdefghijklmnopqrstuvwxyz') for _ in range(r.randint(2,9))) for _ in range(900)]
    words=lambda n:b' '.join(r.choice(w) for _ in range(n)); T=[]
    T.append(('empty',b'')); T.append(('one',b'x')); T.append(('short',b'Fable: The Lost Chapters\r\n')); T.append(('repeated',b'ab'*9000)); T.append(('zeros',bytes(70000)))
    T.append(('random',bytes(r.getrandbits(8) for _ in range(20000)))); T.append(('words',words(3000))); T.append(('binary',b''.join(bytes([r.choice((0,0,0,1,255)),r.getrandbits(8),0,0]) for _ in range(8000))))
    p=words(6500); T.append(('window',p+bytes(r.getrandbits(8) for _ in range(3000))+p[:34000]))   # longer than the 32K window, with matches from behind and beyond it
    a,b=1,2; s=b''                                       # counts that grow like Fibonacci numbers: code lengths beyond 15 bits
    L=[]
    for k in range(21): L+=[k+33]*a; a,b=b,a+b
    r.shuffle(L); T.append(('fibonacci',bytes(L))); return T
LEVELS=(1,6,9)
