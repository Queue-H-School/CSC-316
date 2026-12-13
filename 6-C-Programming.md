# C Programming

```c
# include <stdio.h>

int main(void) {
    // do stuff
    return 0;
}
```
## Data Types
<u>Integers</u>  
*default signed, but can be unsigned*  
\- int (4 bytes)  
\- short int  
\- long int  
\- byte

<u>Floats</u>  
\- float (single precision; 4 bytes)  
\- double (double precision; 8 bytes)  
\- long double (extended precision; ~12 bytes)  
*floats have precision loss*

<u>Boolean</u>  
\- 1 bit  
\- "true" or "false"

<u>Other Numbers</u>  
\- Octal  
\- Hexadecimal (begin with 0x)  
\- Binary (begin with 0b)

<u>Initializing a Float</u>  
\- can use many sci notation variants to describe floats  
\- append L for long (double precision)  
\- append F for float (single precision)

## Character Handling
<u>Chars</u>  
\- 1 byte  
\- can declare with single quotes  
\- can be signed or unsigned  
\- designed to represent an ASCII value

```c
# include <stdio.h>
# include <ctype.h>
```

`{c} scanf(str, var)` $\rightarrow$ takes in a string from stdin  
`{c}printf(str, var)` $\rightarrow$ prints a string to stdout

`{c} getchar()` $\rightarrow$ scanf but for a single char  
`{c}putchar(ch)` $\rightarrow$ printf but for a single char  
*can be simpler because strings in C are really weird*

## Arrays
\- take up a contiguous space in memory  
\- homogenous data type

```c title:Initialization
int length = 5;

// most common
int arr[length];

// direct initialization
int arr[] = {1, 2, 3, 4};

// set all to zeros
int arr[length] = {0};

// designated initialization
int arr[length] = {[0] = 1, [2] = 3}
```

<u>Sizeof</u>  
`{c}int length = sizeof(arr)`  
\- only works in the initial scope  
\- returns the length in bytes, so divide by element size  
`{c}int length = sizeof(arr) / sizeof(arr[0])`  
`{c}define SIZE ((int) (sizeof(arr) / sizeof(arr[0]))`

<u>Passing Arrays</u>  
\- hold a length variable to pass along

<u>Array Out of Bounds</u>  
\- out of bounds can cause weird problems, but won't throw an error

<u>Matrices</u>  
\- array of arrays  
`{c}int m[5][9];`  
\- still in contiguous memory  
`{c}m[0, 9] = m[1, 0]`  
\- can still initialize directly (as a 2d or 1d array)

## Strings
\- null char `\0` marks the end

<u>Literals</u>  
`char *foo = "bar";`  
\- double quotes  
\- escape sequences  
\- compiler joins two strings next to each other  
`printf("hello " "world!");`  
\- $n+1$ bytes (to account for null char)

<u>Literal Operations</u>  
\- subscription  
`char ch = "foo"[0];`  
\- immutable

<u>String Vars</u>  
`char str[STR_LEN + 1]`  
\- holds a buffer (allows room for null char)  
\- if buffer has too much space, it pads with `\0`

<u>Pointers vs Arrays</u>  
`char arr[LEN];`  is an array of chars  
`char *ptr;`  points to the start of a string

## Structs
\- java object (but not as cool)

```c title:BuildStruct
struct p = buildStruct(param1, param2, param3);

struct newStruct (param1, param2, param3) {
	struct otherStruct s;
	p.param1 = param1;
	p.param2 = param2;
	p.param3 = param3;
	return p;
} optVar1, etc;
```

<u>Params</u>  
\- access with `.paramName`  
\- called designated initializer  
\- can perform operations

### Enums

```c
enum suit {CLUBS, DIAMONDS, HEARTS, SPADES};
enum dept {RESEARCH = 100, PRODUCTION = 30, SALES = 75};

```

<u>Usage</u>  
\- similar to `TYPEDEF`  
\- multiple enum constants can have the same value  
\- don't put integers, those should be the access values
