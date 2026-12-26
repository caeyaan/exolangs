#include "./kak-.h"
#include <stdio.h>

void WarnBadArgs(void);
void WarnExecutionFailed(void);

int main(int argc, char *argv[])
{
    puts("Hi :]");

    InitTape();
    ImportSource(argv[1]);
    
    return 0;
}
