Luhn
====

## Description ##

Tiny CLI program for calculating control number using [Luhn algorithm](https://en.wikipedia.org/wiki/Luhn_algorithm).  

Made for POSIX systems. (Linux, MacOS, etc.)  
Compiles with both "GCC" and "Clang" compilers.


Inspired by 'coreutils' flavour.  
Handcrafted with love without use of Ai.

***

## Installation: ##

### Get the code. ###

```bash
git clone https://github.com/sangliersangre/luhn
cd luhn
```
### Build. ###

```bash
make
sudo make install
```

Or manually compile:
```bash
cc -O2 -std=c2x -Wall luhn.c -o luhn
```


***

## USAGE: ##

1. <code>__$> luhn 1234567__</code>  
       Output:  
         1234567**x**  
    * <code>__$> luhn 1234567 7654321 ...__</code>  
       Output:  
         1234567**x**  
         7654321**y**  
         ...  

2. <code>__$> luhn -s 1234567__</code> <code>&nbsp;&nbsp;&nbsp;&nbsp;</code> (or: <code>*luhn --single 1234567*</code>)  
       Output:  
         **x**  

    * <code>__$> luhn -s 1234567 7654321 ...__</code>  
       Output:  
         **x**  
         **y**  
         **...**  

3. <code>__$> luhn -v 1234567__</code> <code>&nbsp;&nbsp;&nbsp;&nbsp;</code> (or: <code>*luhn --verbose 1234567*</code>)  
       Output:  
       ```
         Input parameter [1]: 1234567  
             Counted Luhn algorithm digit: x  
             Concatenated string: 1234567x  
       ```

    * <code>__$> luhn -v 1234567 7654321__</code>  
       Output:  
       ```
         Input parameter [1]: 1234567  
             Counted Luhn algorithm digit: x  
             Concatenated string: 1234567x  
         Input parameter [2]: 7654321  
             Counted Luhn algorithm digit: y  
             Concatenated string: 7654321y  
         ...  
         ```

4. <code>__$> luhn -c[v/s/i] 1234567 [...]__</code> <code>&nbsp;&nbsp;&nbsp;&nbsp;</code> (or: <code>*luhn --color 1234567*</code>)  
       *Coloured* output.  

5. <code>__$> luhn [-c] --check 1234567 [...]__</code>  
       Output:
       ```
         1234567 is NOT VALID! (Last digit should be: 6)
       ```  

6. <code>__$> cat filename1.txt | luhn -i[cv]__</code> <code>&nbsp;&nbsp;&nbsp;&nbsp;</code> (or: <code>*... | luhn --stdin [--color --verbose]*</code>)  
       Output:  
         1234567**x**  
         7654321**y**  
         ...  
          <code>&nbsp;&nbsp;&nbsp;&nbsp;</code>  
          OR  
          <code>&nbsp;&nbsp;&nbsp;&nbsp;</code>  
<code>__$> cat filename1.txt | luhn -i[cv] --check__</code> <code>&nbsp;&nbsp;&nbsp;&nbsp;</code> (or: <code>*... | luhn --stdin --check*</code>)  
       Output:  
         1234567**x** is valid  
         7654321**y** is NOT VALID! (Last digit should be: z)  
         ...  

7. <code>__$> luhn -i < filename1.txt > filename2.txt__</code>  
       Input:<code>&nbsp;&nbsp;<-<-<&nbsp;</code>  filename1.txt  
       Output:<code>&nbsp;>->->&nbsp;</code>  filename2.txt  
       
       <code>&nbsp;&nbsp;&nbsp;&nbsp;</code>  
       OR  
       <code>&nbsp;&nbsp;&nbsp;&nbsp;</code>  
  <code>__$> luhn -i --check < filename1.txt > filename2.txt__</code>  
        Input:<code>&nbsp;&nbsp;<-<-<&nbsp;</code>  filename1.txt  
        Output:<code>&nbsp;>->->&nbsp;</code>  filename2.txt  

***
