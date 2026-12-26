# C8 syntax

C8 is a super small c-like language. So here's what you need to know.

## General program structure

Statements are separated by `;`, and `//` starts a comment:
```
// comment
statement; // comment
statement; statement;
```

There's no `/* */` inline comments.

### Object naming rules

Both variables and functions can contain the following characters:
- Letters, uppercase and lowercase
- Underscore (`_`)
- A point (`.`)

The point becomes useful when pretending of having structs and classes :)

### Values rules

Numbers are always 8 bit integers. Valid integers: `100`, `05`, `-2`.

Hex starts with **0x** prefix: `0x40000000`.

Characters can get converted to numbers if they're inside single quotes: `'e'` becomes 65.


## Variables

Two types exist:
- **byte**: 8 bit signed integer
- **addr**: 64 bit unsigned iteger
Casts are always implicit.

Declaring variables:
```C8
byte x = 5;
```

Local variables exist, and work the same as in C:
```C8
{
    byte x = 5;
}
// can't access x here
```

To set a variable to anything afterwards:
```C8
x = 6;
x = y
```

> [!NOTE]
> Expressions are **not** evaluated. These are not valid:
```C8
x = 5 + 3;
// nor
x = y * 4;
```

## Arithmetics

There are a couple of operations, which translate easily from C:
```C
x += y;
x -= y;
x ~= y;
x &= y;
x |= y;
x = x > y;
x = x < y;
```

become:
```C8
x + y;
x - y;
x ~ y;
x & y;
x | y;
x > y;
x < y;
```

## Memory access

Addresses are 32 bit integers, while read values are still 8 bit integers.

To read from an address:
```C8
byte x = [0x40000000] // intereted as 32 bit hex
```

To write to one, invert it:
```C8
[0x40000000] = x;
```

To get the address of a value:
```C8
byte x;
addr address = $x;
```

> [!NOTE]
> The following two lines are equal:
> ```C8
> x = 5;
> [$x] = 5;
> ```

## Control-flow

If-statements work like in C, except they never contain an expression. Instead, they only check if a specific **variable** (or constant value) is non-zero, which means true.

The `if` and `else` keywords are used:
```C8
if (x) doStuff();
else {
    doOtherStuff();
    x = 1;
}
```

This applies for while loops too, which use the `while` keyword:
```C8
while (x) {
    index + 1;
    doStuff(index);

    x = 5; x < index; // this is essentially the condition
}
```

Finally, `goto` is used for everything else:
```C8
    goto label;
label:
    x = 5;
```

## Functions

Functions are declared with the `fn` keyword. They don't have parameters, but you can use the builtin global variable **eax** inside it.

```C3
fn increment()
{
    eax + 1;
}

byte x = 0;
increment(x);
x = eax;

// now x is 6
```

The way it works is essentially that the value inside the parentheses is what eax gets set to.

Functions don't have return values, so the following code is not valid:
```C8
x = increment(x)    // wrong!
```

Note that, since return doesn't exist, you use gotos instead:
```C8
fn Check()
{
    if (something) {
        eax = 0;
        goto return;
    }
    eax + 1;

    if (somethingElse) goto return;
    eax + 2;

    return:
}
```

----------

# Preprocessor

Starts with `#` in gcc-style preprocessor directives.

## Inline binary

You can insert hex inside your program like this:
```C8
#bin 0x01D8
```

That hex will be directly included in the compiled output.

## Merging files together

To insert another file's contents:
```C()
#include "io.c8"
#include "validCode.txt" // extension doesn't matter
```

Header files just aren't a thing here.

## Including hex files

To parse and include the binary parsed from an hex file into the final executable:
```c8
#hex "file.hex"
```

The expected syntax from such file is:
* Numbers and uppercase letters A-F are interpreted as hex.
* Comments start with `#` and/or `;`.
* Everything else is ignored

> [!NOTE]
> Example hex file:
> ```hex
> # this program evaluates something
> B8 3C 00 00 00    ; set eax to 60
> this text is invalid but ignored
> ```
