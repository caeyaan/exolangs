# print("hi") in Kak-

This is my journey of printing "hi" with Kak-. This is *also* the **actual source code**.
Compile it if you don't believe me.
```sh
../Kak- hi.kakm.md hi
```

## Finding the right bits

i wanted to make an Hello World program. instead, i think i'll just make "hi"...
which in hex is `68 69` (lol)

that's `0110 1000 0110 1001` in binary.

## Final code

Here it is:

|0  |1  |1  |0  |
|---|---|---|---|
|   | ! | ! |!I!|
|---|---|---|---|

|1  |0  |0  |0  |
|---|---|---|---|
| ! |!I!|!I!|!I!|
|---|---|---|---|

|0  |1  |1  |0  |
|---|---|---|---|
|!I!| ! | ! |!I!|
|---|---|---|---|

|1  |0  |0  |1  |
|---|---|---|---|
| ! |!I!|!I!| ! |
|---|---|---|---|


## Closing thoughts

Never doing this again. Tho to sum up:
- to put a one, use 
    `[exclamation point]`
- to put a zero, use 
    `[exclamation point] [uppercase i] [exclamation point]`

> Quick note:
> isn't it fun how this whole source file is fully viewable as markdown
> fr you can compile ts lol
