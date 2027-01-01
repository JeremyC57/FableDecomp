/* rt.c : packs the texts of a file with the units' functions, unpacks each with the landed inflate rows, writes the packed bytes */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct { unsigned char* next_in; unsigned avail_in; unsigned long total_in; unsigned char* next_out; unsigned avail_out; unsigned long total_out; char* msg; void* state; void* zalloc; void* zfree; void* opaque; int data_type; unsigned long adler, reserved; } z_stream;
int __cdecl z_deflateInit2_(z_stream*, int, int, int, int, int, const char*, int); int __cdecl z_deflate(z_stream*, int); int __cdecl z_deflateEnd(z_stream*);
int __cdecl z_inflateInit2_(z_stream*, int, const char*, int); int __cdecl z_inflate(z_stream*, int); int __cdecl z_inflateEnd(z_stream*);
static unsigned char out[0x40000], back[0x40000];
static unsigned get(FILE* f) { unsigned v; if (fread(&v, 4, 1, f) != 1) return 0xffffffff; return v; }
int main(int argc, char** argv)
{
    FILE* f = fopen(argv[1], "rb"); FILE* o = fopen(argv[2], "wb"); static const int levels[3] = { 1, 6, 9 }; unsigned n; int l, k, bad = 0, runs = 0;
    while ((n = get(f)) != 0xffffffff) {
        unsigned char* d = (unsigned char*)malloc(n + 1); fread(d, 1, n, f);
        for (l = 0; l < 3; ++l) for (k = 0; k < 3; ++k) {
            z_stream z; unsigned h = k ? n / 2 : 0, size; int r; memset(&z, 0, sizeof z); ++runs;
            if (z_deflateInit2_(&z, levels[l], 8, 15, 8, 0, "1.2.1", sizeof z)) { ++bad; continue; }
            z.next_out = out; z.avail_out = sizeof out;
            if (k) { z.next_in = d; z.avail_in = h; if (z_deflate(&z, k == 1 ? 1 : 2)) ++bad; }
            z.next_in = d + h; z.avail_in = n - h; if (z_deflate(&z, 4) != 1) ++bad;
            size = z.total_out; fwrite(&size, 4, 1, o); fwrite(&z.data_type, 4, 1, o); fwrite(out, 1, size, o); if (z_deflateEnd(&z)) ++bad;
            memset(&z, 0, sizeof z); memset(back, 0xa5, n + 8); if (z_inflateInit2_(&z, 15, "1.2.1", sizeof z)) { ++bad; continue; }
            z.next_in = out; z.avail_in = size; z.next_out = back; z.avail_out = sizeof back; r = z_inflate(&z, 4);
            if (r != 1 || z.total_out != n || memcmp(back, d, n) || back[n] != 0xa5) { ++bad; printf("run %d: r %d, %lu of %u bytes\n", runs, r, z.total_out, n); }
            z_inflateEnd(&z);
        }
        free(d);
    }
    fclose(o); printf("runs %d, wrong %d\n", runs, bad); return bad;
}
