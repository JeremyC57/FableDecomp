import re,glob,os
U=os.environ['L']+'/w/zt/u2.cpp'; K=os.environ['L']+'/kit_C_ZTREES_1/st/'; C0='rebuild/src/compiled/00/c0/'
t=open(U).read(); i=t.index('typedef unsigned char  Byte;'); t=t[i:]
def r(a,b,n=1):
    global t; assert t.count(a)==n,(a,t.count(a)); t=t.replace(a,b)
m=re.search(r'\(unsigned\)\s*tree\[m\]\.Len != \(unsigned\)\s*bits',t); t=t.replace(m.group(0),'tree[m].Len != (unsigned) bits')
m=re.search(r's->data_type = bin_freq > \(ascii_freq >> 2\) \? Z_BINARY : Z_ASCII;',t); t=t.replace(m.group(0),'s->data_type = (Byte)(bin_freq > (ascii_freq >> 2) ? Z_BINARY : Z_ASCII);')
H='''// _tr_flush_block(deflate_state* s, charf* buf, ulg stored_len, int eof) -- zlib 1.2.1 trees.c: choose the cheapest coding of the block (stored, static or dynamic trees) and write it
// Vendor-proof: zlib-1.2.1(trees.c) __tr_flush_block -- 485 bytes verified against Fable.exe 0x00C057D0
// Leaf: __tr_flush_block
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C057D0, 485 bytes, __cdecl.
//
// Unit: trees.c of zlib 1.2.1, the eighteen functions of Fable.exe from 0x00C03EE0 to 0x00C057D0 in the order of the file. The rows of the other seventeen include
// this file. Version: Fable.exe holds "deflate 1.2.1" and "inflate 1.2.1", and the code uses the byte data_type of deflate_state (0x00C057E5 and 0x00C0500C, +0x1C).
// Compiled as C, as zlib is. The local functions are static with their callers in the file, so VC7.1 passes their arguments in registers of its own choice, as
// Fable.exe does. _tr_tally has no address: deflate.h expands it in deflate.c, and nothing in Fable.exe calls it. bi_reverse is expanded in gen_codes.
// /GS: gen_codes 0x00C05230 keeps next_code[MAX_BITS+1] on the stack; it reads the security cookie 0x0139C8A8 and calls __security_check_cookie 0x00BFE9F9.
// The tables have the values of trees.h and were checked against Fable.exe: extra_lbits 0x012AED48, extra_dbits 0x012AEDC0, bl_order 0x012AEE84, static_ltree
// 0x012AEE98, static_dtree 0x012AF318, _dist_code 0x012AF390, _length_code 0x012AF590, base_length 0x012AF690, base_dist 0x012AF708. VC7.1 folds
// send_code(s, END_BLOCK, static_ltree) in _tr_align only if it sees them.
// Altered from zlib's file: the declarations of zlib.h, zutil.h and deflate.h that it needs stand in front, the parameters have prototypes, the DEBUG, GEN_TREES_H
// and STDC branches are left out.
/* trees.c -- output deflated data using Huffman coding
 * Copyright (C) 1995-2003 Jean-loup Gailly
 * For conditions of distribution and use, see copyright notice in zlib.h
 */
'''
z=open(os.environ['ZL']+'/zlib.h',encoding='latin1').read(); H+=z[:z.index('\n\n  The data format')].rstrip()+'\n*/\n'
t=re.sub(r'// trees\.c / trees\.h tables[^\n]*\n','',t)
t=re.sub(r'// trees\.c tables, defined as zlib[^\n]*\n(?://[^\n]*\n)*','// Tables (trees.c, trees.h)\n',t)
f=glob.glob(C0+'*_00c057d0.cpp')[0]; os.makedirs(K+C0,exist_ok=True); open(K+f,'w').write(H+t.rstrip('\n')+'\n'); print(f,len((H+t).split('\n')))
