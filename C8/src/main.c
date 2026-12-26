#include <stdio.h>
#include <string.h>


/* * * * * * * *
 * BASIC TYPES *
 * * * * * * * */

enum TokenType {
    TOKEN_KEYWORD,
    TOKEN_WORD,
    TOKEN_STRING,
    TOKEN_NUMBER,
    TOKEN_OPEN_PAREN,
    TOKEN_CLOSE_PAREN,
};
int curLine = 0;
int curChar = 0;

void Say(char* msg)
{
    printf("[x.x]» %s\n", msg);
}


/* * * * * * * * *
 * DICTIONARIES  *
 * * * * * * * * */

#define MAX_DICT_SIZE 100 // Maximum number of elements in the map
#define MAX_WORD_LEN 81 // Maximum number of elements in the map

enum KeyType {
    BYTE,
    ADDR,
    FUNC,
};

typedef struct Dict {
    int size;
    int type;
    char keys[MAX_DICT_SIZE][MAX_WORD_LEN];
    int values[MAX_DICT_SIZE];
} Dict;


// Function to get the index of a key in the keys array
int DictGetIndex(Dict* s, char key[])
{
    for (int i = 0; i < s -> size; i++) {
        if (strcmp(s -> keys[i], key) == 0) {
            return i;
        }
    }
    return -1; // Key not found
}

// Function to insert a key-value pair into the map
void DictInsert(Dict* s, int type, char key[], int value)
{
    int index = DictGetIndex(s, key);
    if (index == -1) { // Key not found
        strcpy(s -> keys[s -> size], key);
        s -> values[s -> size] = value;
        s -> size++;
    }
    else { // Key found
        s -> values[index] = value;
    }
    s -> type = type;
}

// Function to get the value of a key in the map
int DictGet(Dict* s, char key[])
{
    int index = DictGetIndex(s, key);
    if (index == -1) { // Key not found
        return -1;
    }
    else { // Key found
        return s -> values[index];
    }
}

// Function to print the map
void DictPrintMap(Dict* s)
{
    for (int i = 0; i < s -> size; i++) {
        printf("%s: %d\n", s -> keys[i], s -> values[i]);
    }
}


/* * * * * * * * *
 * IMPORT SOURCE *
 * * * * * * * * */

#define MAX_SOURCE_SZ 8192
#define MAX_OUTPUT_SZ 32768

/*
void ImportSourceCode(const char *sourcePath) {
    unsigned char buf[8193];
    FILE *f = fopen(sourcePath, "rb");
    if (!f) { perror(sourcePath); Running = 0; return; }

    size_t n = fread(buf, 1, sizeof buf, f);
    fclose(f);

    if (n > 8192 || n % 2) {
        fprintf(stderr, "Invalid program size: %zu bytes\n", n);
        Running = 0;
        return;
    }

    instrCount = (int)(n / 2);
    for (int i = 0; i < instrCount; ++i) {
        sourceCode[i][0] = buf[2*i] >> 4;
        sourceCode[i][1] = buf[2*i] & 15;
        sourceCode[i][2] = buf[2*i+1] >> 4;
        sourceCode[i][3] = buf[2*i+1] & 15;
    }
}
*/


/* * * * * * * * * *
 * COMPILER ARRAYS *
 * * * * * * * * * */

#define SCOPE_LEVELS 128

Dict objects[SCOPE_LEVELS];
int CurrentScope = 0;


/* * * * * * * * * * *
 * MAIN ENTRY POINT  *
 * * * * * * * * * * */

int main(int argc, char* argv[])
{
    putchar(10);
    if (argc != 3)
    {
        Say("Expected 2 arguments: source and output filenames");
        return 1;
    }


    DictInsert(&objects[0], BYTE,"Apples", 5);
    DictPrintMap(&objects[0]);

    putchar(10);
    Say("Compiled successfully!");
    return 0;
}
