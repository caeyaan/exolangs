#include <stdio.h>
#include <sys/stat.h>

#define HEADERS_SZ 120
#define TAPE_SZ 256
#define CODE_MAX_SZ 65536

char src[CODE_MAX_SZ / 4];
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


int GetFormattedSourceCode(char* filename)
{
    Say("Opening source and ignoring unkown characters...");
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
    while (r < 65536 && usrc[r])
    {
        char c = usrc[r++];
        if (
            c == '+' || c == '-' ||
            c == ',' || c == '.' ||
            c == '[' || c == ']' ||
            c == '<' || c == '>'
        ) {
            src[w++] = c;
            putchar(c);
        }
    }
    putchar(10);
    putchar(10);
    return w;
}


int TranslateCharactersToML(int srcLen)
{
    if (srcLen == -1) return -1;
    Say("Translating BF into x86_64...");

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
        code[w++] = 0x00;
        code[w++] = 0x01;
        code[w++] = 0x00;
        code[w++] = 0x00;
    }

    w += TAPE_SZ;
    while (r < srcLen)
    {
        char c = src[r++];

        // eax is pointer to current cell in tape

        switch (c) {
            case '+': // inc [eax]
                code[w++] = 0xFE;
                code[w++] = 0x00;
                break;
            case '-': // dec [eax]
                code[w++] = 0xFE;
                code[w++] = 0x08;
                break;
            case '[': // je
                // cmp [rax] == 0
                code[w++] = 0x80;
                code[w++] = 0x38;
                code[w++] = 0x00;

                // je <placeholder (0)>
                code[w++] = 0x0F;
                code[w++] = 0x84;
                returnStack[returnStackSize++] = w;
                w += 4; // ignore displacement, will be set later
                break;
            case ']': // jne
                // cmp [rax] == 0
                code[w++] = 0x80;
                code[w++] = 0x38;
                code[w++] = 0x00;

                // jne back to `[`
                code[w++] = 0x0F;
                code[w++] = 0x85;
                int jneDisplacement = w;
                w += 4; // ignore displacement, will be set later

                int afterJne = w;
                int jeDisplacement = returnStack[--returnStackSize];
                int loopBodyStart = jeDisplacement + 4;

                // jne displacement = loopBodyStart - address after JNE
                unsigned int displacementResult = (unsigned int)(loopBodyStart - afterJne);

                unsigned _BitInt(32) bytes = (unsigned _BitInt(32)) displacementResult;
                code[jneDisplacement + 0] = bytes & 0x000000FF;
                code[jneDisplacement + 1] = (bytes & 0x0000FF00) >> 8;
                code[jneDisplacement + 2] = (bytes & 0x00FF0000) >> 16;
                code[jneDisplacement + 3] = (bytes & 0xFF000000) >> 24;

                // je displacement = address after JNE - address after JE
                displacementResult = (unsigned int)(afterJne - (jeDisplacement + 4));
                bytes = (unsigned _BitInt(32)) displacementResult;
                code[jeDisplacement + 0] = bytes & 0x000000FF;
                code[jeDisplacement + 1] = (bytes & 0x0000FF00) >> 8;
                code[jeDisplacement + 2] = (bytes & 0x00FF0000) >> 16;
                code[jeDisplacement + 3] = (bytes & 0xFF000000) >> 24;
                break;
            case '>': // inc eax
                code[w++] = 0xFF;
                code[w++] = 0xC0;
                break;
            case '<': // dec eax
                code[w++] = 0xFF;
                code[w++] = 0xC8;
                break;
            case ',':
                // ebx = eax (backup)
                code[w++] = 0x8B;
                code[w++] = 0xD8;
                {
                    // eax = syscall 'read'
                    code[w++] = 0xB8;
                    w += 4;
                    // edi = fd 'stdin'
                    code[w++] = 0xBF;
                    w += 4;
                    // esi (buff) = eax
                    code[w++] = 0x89;
                    code[w++] = 0xDE;
                    // edx (bytes to read) = 1
                    code[w++] = 0xBA;
                    code[w++] = 0x01;
                    w += 3;
                    // syscall
                    code[w++] = 0x0F;
                    code[w++] = 0x05;
                }
                // eax = ebx (restore backup)
                code[w++] = 0x8B;
                code[w++] = 0xC3;
                break;
            case '.':
                // ebx = eax (backup)
                code[w++] = 0x8B;
                code[w++] = 0xD8;
                {
                    // eax = syscall 'write'
                    code[w++] = 0xB8;
                    code[w++] = 0x01;
                    w += 3;
                    // edi = fd 'stdout'
                    code[w++] = 0xBF;
                    code[w++] = 0x01;
                    w += 3;
                    // esi (buff) = eax
                    code[w++] = 0x89;
                    code[w++] = 0xDE;
                    // edx (bytes to write) = 1
                    code[w++] = 0xBA;
                    code[w++] = 0x01;
                    w += 3;
                    // syscall
                    code[w++] = 0x0F;
                    code[w++] = 0x05;
                }
                // eax = ebx (restore backup)
                code[w++] = 0x8B;
                code[w++] = 0xC3;
                break;
        }
    }
    // exit
    {
        // edi = [eax]
        code[w++] = 0x8B;
        code[w++] = 0x38;
        // eax = syscall 'exit'
        code[w++] = 0xB8;
        code[w++] = 0x3C;
        code[w++] = 0x00;
        code[w++] = 0x00;
        code[w++] = 0x00;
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


int OutputFinalExecutable(int outputLen, char* filename)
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
    
    // I'm a big brain fuckass
    if (!OutputFinalExecutable(TranslateCharactersToML(GetFormattedSourceCode(argv[1])),argv[2]))
    {
        Say("Compiled correctly!");
        return 0;
    }
    
    Say("You brainfuck'd up. :3");
    return 1;
}
