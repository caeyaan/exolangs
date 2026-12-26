#include <stdio.h>


int main(int argc, char *argv[]) {
    // init
    char src[56];
    int stack[64];

    // get src
    scanf("%55s", src);

    // interpret
    for (int i=0; src[i]!='\0'; i++) {
        if (src[i] == '+')
            stack[0] += stack[1];
        if (src[i] == '-')
            stack[0] -= stack[1];
        if (src[i] >= '0' && src[i] <= '9')
            stack[0] = src[i] - '0';
        if (src[i] == '.')
            printf("%d", stack[0]);
    }

    // close
    return 0;
}
