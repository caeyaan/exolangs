Simple **brainfuck** compiler.

There's literally no optimizations right now.
```bf
+++++
```
becomes:
```asm
inc     [eax]
inc     [eax]
inc     [eax]
inc     [eax]
inc     [eax]
```

and so on.

But it does work! It has nested loops, a stack, integers and file IO.

One thing, you shouldn't go out of bounds with `<` nor `>`, you will likely ovewrite some code :P
