# uq.sh : every function of the unit's object against Fable.exe
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_STREAMTAB_1; . $L/e_g.sh; export L S FABLE_EXE; cd $S/wt_cb2_h
o=${1:-00993b50}; while read -r a n; do echo "$a $(python3 $L/tools/eqretail.py $R/e/$o.obj 0x$a "$n" 2>/dev/null | head -1 | cut -c1-90)"; done <<'F'
00993b50 ^\?\?0CDataInputStream@@QAE@PBEJJ
00993af0 ^\?\?0CDataStream@@
00993b10 ^\?\?1CDataStream@@
00993b20 ^\?\?0CDataInputStream@@QAE@XZ
00993e00 ^\?\?0CDataOutputStream@@QAE@XZ
00993e50 WriteUBYTE@CDataOutput
009944a0 ^\?\?0CBufferedFileDataOutputStream
00995dc0 ^\?\?0CCompressedMemoryDataInputStream@@QAE@XZ
00995df0 ^\?\?1CCompressedMemoryDataInputStream
00996af0 ^\?\?0CMemoryDataOutputStream@@QAE@XZ
00996b30 ^\?\?1CMemoryDataOutputStream
00995e70 PeekData@CMemoryDataOutputStream
00996be0 ReadString@CDataInputStream
00996ea0 _GCDataStream@@
00996ed0 _GCDataInputStream@@
00996f00 _GCDataOutputStream@@
00997240 _GCCompressedMemoryDataInputStream@@
009973c0 _GCMemoryDataOutputStream@@
009971e0 _GCBufferedFileDataOutputStream@@
00994400 ^\?\?0CFileDataOutputStream@@
00994430 ^\?\?1CFileDataOutputStream@@
00994700 ^\?\?0CFileDataInputStream@@
00994780 ^\?\?1CFileDataInputStream@@
00996f30 _GCFileDataOutputStream@@
009971a0 _GCFileDataInputStream@@
00994570 OpenMemorySource@CMemoryDataInputStream
00994930 ^\?\?0CMemoryDataInputStream@@QAE@PBXK
00994b40 GetLength@CMemoryDataOutputStream
00995ee0 ^\?\?0CMemoryDataInputStream@@QAE@ABVCMemoryDataOutput
00995f50 ^\?\?0CMemoryDataInputStream@@QAE@ABVCCharString
00996990 ^\?\?0CCompressedMemoryDataInputStream@@QAE@PBXKJ
00996a40 OpenMemorySource@CCompressedMemoryDataInputStream
00996d80 ^\?\?1CDataOutputStream@@
00485420 _GCMemoryDataInputStream@@
0052ada0 ^\?\?0CCompressorZlib@@QAE@XZ
0052ae40 _GCCompressorZlib@@
00405fa0 GetPosition@CDataInputStream@@
F
