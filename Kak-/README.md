# Kak- interpreter in pure C
[Kak-](https://esolangs.org/wiki/Kak-) is a subset of [Kak](https://esolangs.org/wiki/Kak), which is Turing complete while having just two instructions.
It operates on a tape with 1 bit cells initialized to 0.

The instructions are:
- `!`: move pointer to the right, then flip the bit in cell
- `I`: if bit is 0 the next instruction will be skipped, then it moves the pointer to the left.

> [!NOTE]
> The original Kak- also has an implicit loop, which is not implemented here.

In this implementation, the tape is only 2048 cells and the source code can be max. 4096 characters. The creator of this project really likes constraints...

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
