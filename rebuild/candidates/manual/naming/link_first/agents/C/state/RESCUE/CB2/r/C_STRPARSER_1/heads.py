# heads.py : the comment lines of the 16 rows (exec'd by mk.py; HD[address])
X={
'009ba1d0':('ReadNextItemAsQuotedString(str) -- skip white space, find the closing quote after the cursor (a backslash skips the next character), copy the text between with each double backslash as one and single ones left out, step past the closing quote; false when there is none','?ReadNextItemAsQuotedString@CStringParser@@QAE_NAAVCCharString@@@Z',105,153),
'009ba390':('ReadLineAsString() -- the text from the cursor to behind the line end, empty when nothing is left; the cursor goes to the next line','?ReadLineAsString@CStringParser@@QAE?AVCCharString@@XZ',183,191),
'009ba5b0':('ReadAsUHUGE() -- skip white space, read decimal digits as an unsigned 64-bit number, step past them','?ReadAsUHUGE@CStringParser@@QAE_KXZ',263,278),
'009b9a20':('SkipUntilString(str) -- the cursor to the next place of str; when there is none, one behind the terminating 0 and false','?SkipUntilString@CStringParser@@QAE_NABVCCharString@@@Z',330,347),
'009b9aa0':('SkipUntilWholeString(str) -- the cursor to the next place of str that has no letter, digit or _ before and after it; false and no move when there is none','?SkipUntilWholeString@CStringParser@@QAE_NABVCCharString@@@Z',351,376),
'009b9ba0':('SkipPastString(str) -- SkipUntilString, then behind str','?SkipPastString@CStringParser@@QAE_NABVCCharString@@@Z',380,387),
'009b9c00':('SkipPastWholeString(str) -- SkipUntilWholeString, then behind str','?SkipPastWholeString@CStringParser@@QAE_NABVCCharString@@@Z',391,398),
'009b9c60':('SkipWhitespace() -- the cursor past white space; returns the number of characters','?SkipWhitespace@CStringParser@@QAEJXZ',402,422),
'009b9ce0':('SkipUntilWhitespace() -- the cursor to the next white space or the end; returns the number of characters','?SkipUntilWhitespace@CStringParser@@QAEJXZ',426,441),
'009b9d70':('SkipPastNewline() -- the cursor behind the next run of line-end characters; returns the number of characters','?SkipPastNewline@CStringParser@@QAEJXZ',445,466),
'009b9e00':('SkipPastNextItemIfIs(str) -- skip white space and step past str when it stands there; else the old cursor and false','?SkipPastNextItemIfIs@CStringParser@@QAE_NABVCCharString@@@Z',470,494),
'009b9940':('SetStringPos(n) -- the cursor to character n, InQuotes counted from the start of the text','?SetStringPos@CStringParser@@QAEXK@Z',498,502),
'009b9570':('CalcInQuotes(in_quotes, pstart, pend) const -- in_quotes turned over once for each quote between the two pointers','?CalcInQuotes@CStringParser@@IBE_N_NPBD1@Z',517,528),
'009b9ee0':('ReadNextNumber(item) -- digits, one point and a leading minus at the cursor as an integer or, with a point, a float item','?ReadNextNumber@CStringParser@@IAE_NAAVCParsedItem@@@Z',534,569),
'009b9fc0':('ReadNextString(item) -- letters, digits and _ at the cursor as a string item','?ReadNextString@CStringParser@@IAE_NAAVCParsedItem@@@Z',573,594),
'009b99c0':('ReadNextSymbol(item) -- the one character at the cursor as a symbol item; false at the end','?ReadNextSymbol@CStringParser@@IAE_NAAVCParsedItem@@@Z',598,611)}
W_='''// They stand in one file because Fable.exe expands CalcInQuotes in some of them and calls it in others, and the finders above call the
// functions below them.
'''
HD={}
for a,(d,s,x,y) in X.items():
    h='// CStringParser::%s\n// Leaf: %s\n// Retail: Fable.exe @ 0x%s; lib_string_parser.cpp lines %d to %d (FableWin.pdb).\n'%(d,s,a.upper(),x,y)
    if a=='009b9570': h+='// This file holds %d functions of lib_string_parser.cpp in the order of their source lines:\n'%len(X)+''.join('//   0x%s lines %d to %d CStringParser::%s\n'%(q.upper(),v[2],v[3],v[0].split(' -- ')[0]) for q,v in sorted(X.items(),key=lambda i:i[1][2]))+W_
    HD[a]=h
