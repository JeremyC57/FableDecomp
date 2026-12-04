#ifndef FABLE_ENGINE_WORD_WRAP_WIDE_CHAR_H
#define FABLE_ENGINE_WORD_WRAP_WIDE_CHAR_H

// Wordwrap.obj uses native wchar_t even in callers built with VC7.1's typedef-wide default.
#ifdef _MSC_VER
typedef __wchar_t FableWordWrapWideChar;
#else
typedef unsigned short FableWordWrapWideChar;
#endif

#endif
