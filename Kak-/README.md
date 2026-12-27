# Kak- interpreter in pure C
[Kak-](https://esolangs.org/wiki/Kak-) is a subset of [Kak](https://esolangs.org/wiki/Kak), which is Turing complete while having just two instructions.
It operates on a tape with 1 bit cells initialized to 0.

The instructions are:
- `!`: move pointer to the right, then flip the bit in cell
- `I`: if bit is 0 the next instruction will be skipped, then it moves the pointer to the left.

> [!NOTE]
> An implicit loop is implemented. If current cell is 0, jumps back to the beginning of the program.

In this implementation the source code can be max. 9362 characters (excluding comments).
The tape can have variable size (see *Preprocess* below) and its default size is 256 cells.

> [!NOTE]
> Since each compiled instruction is 7 bytes long (lol) the maximum output will be about 64 kb.

## Reserved characters

Unkown characters are interpreted as comments (**not** as instructions).
Then of course `!` and `I` are interpreted as instructions.

Finally, the `X` character is interpreted as a no-op and is so included as a NOP in the final executable. It can be skipped etc.

> [!NOTE]
> Usage example for `X`:
> ```Kak-
> I_!IX!        the '_' can be any instruction
> ```

Generally, you should write your comments all lowercase and without `!`. If you do follow those rules, you'll likely be fine.

## Preprocess

Preprocess directives for Kak-?? Yes, lol.

If **at the beginning of the file** you include this string:
```Kak-
.tapesz[x]
```
where `x` is an integer you decide, which shall be less than 65536.

That variable lets you modify the **tape size** (which is 256 by default). So if you set it to 8000, you'll have 8000 cells!

## Example program

    .tapesz[16]
    !   !   !I! !   !I! !I! !I!             ; 'h'
    !I! !   !   !I! !   !I! !I! !           ; 'i'

This will print the binary for 'hi'.
