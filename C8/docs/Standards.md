# C8 Standards

Here the minimum standards for C8 compiler implementations are defined.

> [!NOTE]
> Here the word "object" will be used to refer to a function or a variable.

## Types sizes

* **byte**: 8 bit integer, signed
* **addr**: *at least* 32 bit integer, unsigned

## Scope nesting

128 nested scopes, each with it's own `byte`/`addr` variables.
Functions are awlays global instead.

## Object name

Names shall be 80 characters long at most.

## Number of different objects of the same type

The number of different objects of same type must be at least 256. If possible, no limit should exist.

## Max source/output sizes

The compiler should be able to compile a source file of least 8192 bytes to an output executable of at least 32768 bytes.
