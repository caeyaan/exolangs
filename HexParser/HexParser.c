// Last Updated: 2026-11-26

#include <stdio.h>

typedef unsigned _BitInt(32) NUM;
typedef unsigned _BitInt(4) HEX;

int r;
int w;

#define NOPE 0xFFFFFFFF
#define SOURCE_SZ 16777216
#define OUTPUT_SZ 16777216

unsigned char src[SOURCE_SZ];
unsigned char out[OUTPUT_SZ];
int srcCount;

int ImportSource(const char * sourcePath, unsigned char src[SOURCE_SZ]);
int ExportOutput(const char * sourcePath, unsigned char out[OUTPUT_SZ]);
void PackNybbles(unsigned char out[OUTPUT_SZ]);


void SkipUntil(char endChar)
{
    while (r >= 0 && r < srcCount && src[r] != endChar) {
        r ++;
    }
}


NUM CharHexToInt(char c)
{
    if (c >= 'A' && c <= 'F') {
        c -= 'A';
        return c + 10;
    }
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    return NOPE;
}


void Iterate()
{
    if (src[r] == '#' || src[r] == ';') {
        SkipUntil('\n');
    }
    NUM ret = CharHexToInt(src[r]);
    if (~ret) {
        out[w++] = (unsigned char) ret;
    }
    r++;
}


int main(int argc, char *argv[])
{
    if (argc != 3) {
        printf("2 arguments expected, got %d\n", argc-1);
        printf("Usage: %s source.hex executable\n", argv[0]);
        return 1;
    }
    if (ImportSource(argv[1], src)) {
        return 1;
    }

    while (src[r]) {
        if (r>=srcCount) {
            break;
        }
        Iterate();
    }

    PackNybbles(out);
    ExportOutput(argv[2], out);
    return 0;
}


// Import source
int ImportSource(const char * sourcePath, unsigned char src[SOURCE_SZ])
{
    FILE *f = fopen(sourcePath, "r"); 
    if (!f) {
        perror(sourcePath); 
        return 1;
    }
    size_t n = fread(src, 1, SOURCE_SZ, f);
    srcCount = (int) n;
    fclose(f);

    if (n > SOURCE_SZ-1) {
        fprintf(stderr, "Invalid program size: %zu bytes\n", n);
        return 1;
    }
    src[n] = '\0';
    return 0; 
}


// Export output
int ExportOutput(const char * sourcePath, unsigned char out[OUTPUT_SZ])
{
    FILE *f = fopen(sourcePath, "wb"); 
    if (!f) {
        perror(sourcePath); 
        return 1;
    }
    fwrite(out, sizeof(unsigned char), w, f);
    fclose(f);
    return 0; 
}


// After parsing, each hex is 8 bits.
// So we pack them into 4, ditching the high part:
void PackNybbles(unsigned char out[OUTPUT_SZ])
{
    int n = 0;
    out[n] &= 0x00FF; // I know this is useless, but it looks so cool!!
    for (int i = 0; i+1 < w; i += 2) {
        out[n++] = (out[i] << 4) | out[i + 1];
    }
    if (w % 2) {
        out[n++] = (unsigned char)(out[w-1] << 4);
    }
    w = n;
}
