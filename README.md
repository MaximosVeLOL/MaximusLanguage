# Overview



Basically, think about C++. Now, imagine a modern version of it with all the backwards compatibility removed, and add features that allow code from other programming languages to work together in **unison**.



# Capabilities



It can't do much as of now (11/29/26), we cant print to the console, and the only way of telling that something works is by returning a value or variable in the main() function.





# Basics



Here is everything you need to know at the beginning of this programming journey:



There are # basic types that are listed from the lowest size to the largest:



void (0 bytes)

char (1 byte, always signed unless overridden)

int (**2 bytes** for short, **4 bytes** for normal, 8 bytes for long)

float (**2 bytes** for short, **4 bytes** for normal, **no long**)

double (**no short, 8 bytes** for normal, **16 bytes** for long)



**(Requires an existing definition before using)**

struct (Total size of its member's variables)

class (Total size of its member's variables)







now the basic types that use numbers can be extended or shortened using the keywords "short" and "long", except for the "char" type. short floats are allowed, but not short doubles, which would make it a float, so just use float then. Same for long floats, which would make it a double.



## Variable Ranges



void:		no value

char: 		-128 - 127 (signed), 0 - 255 (unsigned)

short int: 

int:

long int:

short float:

float:

double:

long double:



## \#define



The #define keyword is a very power keyword, which is based off of C++'s **using** keyword and C's existing **#define** expressions.



There are three types of defines:

&#x09;Type

&#x09;Value

&#x09;Expression

Examples of type definitions:



&#x09;```#define type {byte = unsigned char;}```



Examples of value definitions:



&#x09;```#define value {int max = true;}```



Examples of expression definitions:



&#x09;```#define expr max(p1, p2) {p1 + p2;}```



## Compile Time Power



Much like C++, there is a lot of power when having code execute at compile time.

