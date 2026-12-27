#include <stdio.h>
#include <math.h>
#include <sys/stat.h>

#define HEADERS_SZ 120
int TAPE_SZ = 256;
#define CODE_MAX_SZ 65536
#define ABSOLUTELY_MAX_TAPE_SZ 65536

char src[CODE_MAX_SZ / 7];
// init to Ehdr+Phdr:
char code[CODE_MAX_SZ] = {
    0x7f, 0x45, 0x4c, 0x46, 0x02, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x3e, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x78, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x38, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, // p_flags x w r
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xaa, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xaa, 0x00, 0x00, 0x00, // p_filesz, p_memsz
    0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

int returnStack[256];
int returnStackSize;


void Say(char* msg)
{
    printf("[x.x]» %s\n", msg);
}


int ReadTheSourceAndFindKnownSymbols(char* filename)
{
    Say("Opening source and preprocessing...");
    char usrc[CODE_MAX_SZ];
    {
        FILE *fp = fopen(filename, "r");
        int ch;

        if (fp == NULL){
            Say("Unable to open source file.");
            return -1;
        }

        int i = 0;
        while ((ch = fgetc(fp)) != EOF)
            usrc[i++] = ch;

        fclose(fp);
        usrc[i] = 0;
    }

    int r = 0;
    int w = 0;

    // preprocess `.tapesz[x]` at beginning of file
    {
        if (
            usrc[r + 0] == '.' &&
            usrc[r + 1] == 't' &&
            usrc[r + 2] == 'a' &&
            usrc[r + 3] == 'p' &&
            usrc[r + 4] == 'e' &&
            usrc[r + 5] == 's' &&
            usrc[r + 6] == 'z' &&
            usrc[r + 7] == '['
        ) {
            Say("Preprocess directive found!");

            r += 8;
            int possibleTapeSize[32];

            while (usrc[r] != ']' && r < CODE_MAX_SZ)
                r++;

            r--;
            int endOfNumber = r;

            TAPE_SZ = 0;
            while (usrc[r] != '[')
            {
                int i = r - 8;
                possibleTapeSize[i] = usrc[r] - '0';
                TAPE_SZ += possibleTapeSize[i] * pow(10, endOfNumber - r);
                r--;
            }
            TAPE_SZ = (unsigned _BitInt(32)) TAPE_SZ;
            if (TAPE_SZ > ABSOLUTELY_MAX_TAPE_SZ)
            {
                Say(".tapesz too big.");
                TAPE_SZ = ABSOLUTELY_MAX_TAPE_SZ;
            }
            printf("Tape size set to %d cells\n", TAPE_SZ);
        }
    }

    // ignore comments
    while (r < CODE_MAX_SZ && usrc[r])
    {
        char c = usrc[r++];
        if (
            c == '!' || c == 'I' || c == 'X'
        ) {
            src[w++] = c;
            putchar(c); // 65
        }
    }
    putchar(10);
    putchar(10);
    return w;
}


int ConvertUnderstandingIntoActions(int srcLen)
{
    if (srcLen == -1) return -1;
    Say("Translating Kak- into x86_64...");

    int r = 0;
    int w = HEADERS_SZ;

    // set tape[0] vaddr
    {
        // eax = 0x400082
        code[w++] = 0xB8;
        code[w++] = 0x82;
        code[w++] = 0x00;
        code[w++] = 0x40;
        code[w++] = 0x00;
    }
    // jump  by 256
    {
        code[w++] = 0xE9;
        code[w++] = (TAPE_SZ & 0x000000FF);
        code[w++] = (TAPE_SZ & 0x0000FF00) >> 8;
        code[w++] = (TAPE_SZ & 0x00FF0000) >> 16;
        code[w++] = (TAPE_SZ & 0xFF000000) >> 24;
    }

    w += TAPE_SZ;
    const int CODE_START = w;

    while (r < srcLen)
    {
        // eax is pointer to current cell in tape
        switch (src[r++]) {
            case '!':
                // move >
                code[w++] = 0xFF;
                code[w++] = 0xC0;
                // [eax] = ~[eax]
                code[w++] = 0xF6;
                code[w++] = 0x10;
                // padding, so all instructions are 7 bytes.
                code[w++] = 0x90;
                code[w++] = 0x90;
                code[w++] = 0x90;
                break;
            case 'I':
                // cmp [eax], 255
                code[w++] = 0x80;
                code[w++] = 0x38;
                code[w++] = 0xFF;
                // jne, skip 7 + 3 bytes
                code[w++] = 0x75;
                code[w++] = 0x0A;
                // move <
                code[w++] = 0xFF;
                code[w++] = 0xC8;
                break;
            case 'X': // NOP
                for (int i = 0; i < 7; i++)
                    code[w++] = 0x90;
                break;
        }
    }
    // Implicit loop
    {
        // cmp [eax], 255
        code[w++] = 0x80;
        code[w++] = 0x38;
        code[w++] = 0xFF;

        // jne back to...
        code[w++] = 0x0F;
        code[w++] = 0x85;
        // CODE_START
        const int codeStartOffset = CODE_START - w + 4;
        code[w++] = (codeStartOffset & 0x000000FF);
        code[w++] = (codeStartOffset & 0x0000FF00) >> 8;
        code[w++] = (codeStartOffset & 0x00FF0000) >> 16;
        code[w++] = (codeStartOffset & 0xFF000000) >> 24;
    }
    // Convert Tape to ASCII
    {
        // esi = tape start (0x400082)
        code[w++] = 0xBE;
        code[w++] = 0x82;
        code[w++] = 0x00;
        code[w++] = 0x40;
        code[w++] = 0x00;

        // ecx = 256 (loop counter)
        code[w++] = 0xB9;
        code[w++] = (TAPE_SZ & 0x000000FF);
        code[w++] = (TAPE_SZ & 0x0000FF00) >> 8;
        code[w++] = (TAPE_SZ & 0x00FF0000) >> 16;
        code[w++] = (TAPE_SZ & 0xFF000000) >> 24;

        // convert:

        // cmp byte ptr [rsi], 0xFF
        code[w++] = 0x80;
        code[w++] = 0x3E;
        code[w++] = 0xFF;

        // jne IS_ZERO (skip the 3-byte mov and 2-byte jmp)
        code[w++] = 0x75;
        code[w++] = 0x05;

        // [rsi] = '1'
        code[w++] = 0xC6;
        code[w++] = 0x06;
        code[w++] = 0x31;

        // jmp NEXT (skip the 3-byte mov at IS_ZERO)
        code[w++] = 0xEB;
        code[w++] = 0x03;

        // IS_ZERO:
        // [rsi] = '0'
        code[w++] = 0xC6;
        code[w++] = 0x06;
        code[w++] = 0x30;

        // NEXT:
        // inc rsi
        code[w++] = 0x48;
        code[w++] = 0xFF;
        code[w++] = 0xC6;

        // loop convert (branch back 18 bytes)
        code[w++] = 0xE2;
        code[w++] = 0xEE;
    }
    // Write Output
    {
        // eax = syscall 'write'
        code[w++] = 0xB8;
        code[w++] = 0x01;
        w += 3;
        // edi = fd 'stdout'
        code[w++] = 0xBF;
        code[w++] = 0x01;
        w += 3;
        // esi (buff) = 0x400082 (tape[0])
        code[w++] = 0xBE;
        code[w++] = 0x82;
        code[w++] = 0x00;
        code[w++] = 0x40;
        code[w++] = 0x00;
        // edx (bytes to write) = 256
        code[w++] = 0xBA;
        code[w++] = (TAPE_SZ & 0x000000FF);
        code[w++] = (TAPE_SZ & 0x0000FF00) >> 8;
        code[w++] = (TAPE_SZ & 0x00FF0000) >> 16;
        code[w++] = (TAPE_SZ & 0xFF000000) >> 24;
        // syscall
        code[w++] = 0x0F;
        code[w++] = 0x05;
    }
    // exit
    {
        // eax = syscall 'exit'
        code[w++] = 0xB8;
        code[w++] = 0x3C;
        code[w++] = 0x00;
        code[w++] = 0x00;
        code[w++] = 0x00;
        // edi = 0
        code[w++] = 0xBF;
        w += 4;
        // syscall
        code[w++] = 0x0F;
        code[w++] = 0x05;
        // exit code is the cur tape cell value
    }

    printf("%d bytes\n\n", w);
    // change p_filesz, p_memsz
    {
        // p_filesz is 96th byte
        code[96] = (w & 0x000000FF);
        code[97] = (w & 0x0000FF00) >> 8;
        code[98] = (w & 0x00FF0000) >> 16;
        code[99] = (w & 0xFF000000) >> 24;
        // p_memsz is 104th byte
        code[104] = (w & 0x000000FF);
        code[105] = (w & 0x0000FF00) >> 8;
        code[106] = (w & 0x00FF0000) >> 16;
        code[107] = (w & 0xFF000000) >> 24;
    }
    return w;
}


int ShareWithTheWorld(int outputLen, char* filename)
{
    if (outputLen == -1) return -1;
    Say("Preparing final executable...");
    {
        FILE *fp = fopen(filename, "wb");
        if (fp == NULL){
            Say("Unable to open output file.");
            return -1;
        }

        int i = 0;
        while (i < outputLen)
            fputc(code[i++], fp);

        fclose(fp);
    }

    if (chmod(filename, 0755) != 0)
        perror("chmod");

    return 0;
}


int main(int argc, char* argv[])
{
    putchar(10);
    if (argc != 3) {
        Say("Expected 2 arguments: source and output filenames.");
        return 1;
    }
    
    // Kak??
    if (!ShareWithTheWorld(ConvertUnderstandingIntoActions(ReadTheSourceAndFindKnownSymbols(argv[1])),argv[2]))
    {
        Say("Compiled correctly!");
        return 0;
    }
    
    Say("You Kak'd up! >:3");
    return 1;
}
