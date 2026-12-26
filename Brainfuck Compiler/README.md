Simple Brainfuck compiler.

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
