# Kak- interpreter in pure C
[Kak-](https://esolangs.org/wiki/Kak-) is a subset of [Kak](https://esolangs.org/wiki/Kak), which is Turing complete while having just two instructions.
It operates on a tape with 1 bit cells initialized to 0.

The instructions are:
- `!`: move pointer to the right, then flip the bit in cell
- `I`: if bit is 0 the next instruction will be skipped, then it moves the pointer to the left.

> [!NOTE]
> The original Kak- also has an implicit loop, which is not implemented here.

In this implementation, the tape is only 2048 cells and the source code can be max. 4096 characters. The creator of this project really likes constraints...

# Todo
- [x] Make a compiler
- [ ] Add convenient output
- [ ] Add implicit loop

