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
- variables (`sei` , `mut`)
```
  {
    sei x = 5;
    sei mut y = 10;
    y = 0 //ok
    x = 0 //compiler error
  }
 ``` 

## Planned(not implemented yet)


- types , wenn , loops , functions

``` 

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
./build/compiler tets/02_variable.txt
```



