# Compiler Project

A small fun project: a compiler for a programming language with German syntax, written in C++ with its own stack-based VM.

## Example
```
zeig((5 + 2) * 10);
```
Output: `70`
## Features 
- integers and `+ - / *`
- parentheses 
- `zeig` (print)

## Planned(not implemented yet)

- variables (`sei` , `mut`)
- types , wenn , loops , functions

``` 
    sei x = 5;
    sei mut y = 5;
    y = 10; //ok
    x = 10; //compiler error 

    wenn(x > 3){
        zeig(x);
    }
    fuer(i in 0 bis 10 schritt 2)
    {
        zeig(i);
    }
```


## Build
```
cmake -S . -B build
cmake --build build
./build/compiler
```



