#!/usr/bin/env python3
"""emu_listflag.py : emu_valid.py (unchanged, beside this file) with one more kind of memory: --mem listflag:4 = `this` is a list, a ring of 0 to 4 nodes, and the
argument is the flag of a deleting destructor: 0, 1, 2, 3 or a large number, in turn. Same call, same output as emu_valid.py."""
import os,sys; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import emu_valid as E
FLAGS=(0,1,2,3,0xfffffffe,0xffffffff); make=E.make
def own(s,seed):
    if E.RNG[0]!='listflag': return make(s,seed)
    keep=E.RNG; E.RNG=('list',)+keep[1:]
    try: q,this,args,heap=make(s,seed)
    finally: E.RNG=keep
    args[0]=FLAGS[seed%len(FLAGS)]; return q,this,args,heap
E.make=own
if __name__=='__main__': E.main()
