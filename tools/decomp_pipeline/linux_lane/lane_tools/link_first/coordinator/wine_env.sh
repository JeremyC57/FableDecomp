S=/tmp/claude-0/s/998039617953/scratchpad; export S; mkdir -p /run/user/0
export WINEPREFIX=$S/wine/prefix WINEARCH=win32 WINEDEBUG=-all WINEDLLOVERRIDES="mscoree,mshtml=" DISPLAY=
export FABLE_ROOT=/home/user/FableDecomp FABLE_VC71=$S/wine/vc71rtm FABLE_OBJDUMP=objdump FABLE_WINE=wine
export LANDVERIFY_WORK=$S/wine/landverify
export LINK=bufferoverflowu.lib
wineserver -p 2>/dev/null || true
# Compilers on the Linux lane (2026-10-20): FABLE_VC71 is the RTM cl 13.10.3077 (Vc7/bin of the VS .NET 2003 disc,
# archive.org item visual-studio-2003-unpacked, VisualStudio2003.zip SHA-1 298398e607a8e6033abe261987b94cab8fb57c24,
# plus mspdb71.dll/msobj71.dll from Common7/IDE; include/lib symlinked to the DDK tree); VC71_QFE is the DDK 13.10.4035
# build used by --qfe. Keep LINK=bufferoverflowu.lib for /GS test links on both.
export VC71_QFE=$S/wine/vc71
# Vendor source trees (tools/decomp_pipeline/libsig/fetch_vendor_libs.py) and the era SDKs (fetch_sdks.py; SDK_NEEDS.md).
# The SDK variables are not read by the compile path yet: the default include dir stays the DDK set until a re-grade.
export FABLE_THIRDPARTY=$S/thirdparty
export FABLE_WINDDK_INC=$S/wine/winddk/3790.1830/inc/wnet
export FABLE_SDK=$S/sdk
export FABLE_VS2003_INCLUDE=$FABLE_SDK/vs2003/include
export FABLE_DXSDK_SUM2004=$FABLE_SDK/dxsdk_sum2004
export FABLE_DXSDK_APR2005=$FABLE_SDK/dxsdk_apr2005
export FABLE_PSDK=$FABLE_SDK/psdk_feb2003
export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
export FABLE_VS2003_LIB=$S/wine/vs2003lib
export FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003
