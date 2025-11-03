#include <iostream>
#include "Directive.cpp"    // Copies the directive "FROM_FAR" here !
#include "add2.h"           // copies the forward declation from "add2.h" here, so we don't need to write it manually
#include "divide.h"         // We include the function "divide"
#include "divideTwice.h"    // This header includes implicitly the the function "divide". To avoid the duplication, we've used a header guard.

#define NAME "Rined"
#define CAT

void b_fct()
{
    std::cout << "In B" << "\n";
}
void a_fct()
{
    std::cout << "In A" << "\n";
    b_fct();
}

// The function returns the value that the user had previously entered :
int from_user()
{
    int num{};
    std::cout << "Enter an integer value : ";
    std::cin >> num;
    return num;
}

// The function below returns a sum of two numbers, received by the parameters
int add(int x, int y)
{
    int sum = x + y;
    std::cout << x << " + " << y << " = ";
    return sum;
}

// The fct below is an undefined function. It can receive a argument, but it won't use it and no errors will be appear.
void undefined(int, int) // To avoid errors, we delete the identifier and let only the type of the parameters
{
    std::cout << "I don't use any parameter" << "\n";
}

// It's the declaration of the function (the prototype). WARNING : if there are parameters, we must write them, and at the end write a semicolon
void beta();

// Another one
void gamma();

// As you can see, the names of the parameters don't match with those of the definition, but it doesn't matter.
int minus(int y, int x);

// This is the forward declaration of a function defined in an other file "Function.cpp"
int multiply(int a, int b);

// Defined in Function.cpp
int get_integer();

int main()
{
    // INTRODUCTION TO FUNCTIONS
    // A function is a reusable sequence of statements to do a particular job. The function which invocate a function call is named the "caller"
    // and the current function is called "callee". Below there is the morphology of a function
    /*
    returnType functionName(values received from the function call)
    {
        the sequence of statements; (can use received values)
        return "value";
    }
    */
    // In C++, we can't nest functions (imbriquer). We have to write them outside the function main(). But we can call a function in another.
    // When we are calling a function, it's important not to forget to put "()" at the end. Also when we call a function, it must be declared previously

    std::cout << "Start main" << "\n";
    a_fct();
    b_fct();
    std::cout << "End main" << "\n";

    // FUNCTIONs RETURN VALUES  
    // To return a value with a function, we must precise the "returnType", and write "return value;" at the end. The returned-value is copied to the
    // call function in callee. If a returning-value-function doesn't return a value, it will occur an undefined behaviour. A function can return only
    // a single value. 

    int enter{ from_user() };
    std::cout << "The doubled value : " << enter * 2 << "\n";

    // The rule of DRY (don't repeat yourself) : the main goal of functions is to automatate an action that we would have needed to do several times.
    // This is a good example :

    int operA{ from_user() };
    int operB{ from_user() };
    std::cout << operA << " + " << operB << " = " << operA + operB << "\n";

    // INTRO TO FUNCTION PARAMETERS AND ARGUMENTS
    // Parameter : a variable used in the header of a function. We initialize them between perenthesis. If they are several, we can separate by a comma.
    // Argument : value passed from the caller to the function when a call function is made. The value is wroten in the perenthesis.
    // We use parameters and arguments when we want to give a function some data to work with. Example :

    int alpha{ from_user() };
    std::cout << add(alpha, 6) << "\n"; // This function has arguments which will be copied in the order to the parameters of the function

    // If after sending arguments to a function, we finally don't need them, we can simply let the function undefined. That means that in parenthesis
    // we would write only (int). This avoid the programmer to put of all the arguments ever declared, because an undefined function can receive them
    // without providing an error. (even if it doesn't use these parameters). Example :

    undefined(7,6);  // We sent a value which won't be used. However no errors will appear.

    // LOCAL SCOPE
    // When we create variables or parameters in a function, they have a lifetime during which we can use them again, until they are destroyed. 
    // The variable is usuable from the initialization to the destruction, which happen when the function ends. the place which determines where the
    // varibale can be used is called "local scope". The variable defined in a function cannot be used in another one, because it is out of scope.
    // That's why we can use the same identifier in different functions.

    // EFFICIENT USE OF FUNCTIONS
    // 4 good ways to use correctly the functions :
    // 1) if a group of statements reapeat => make a function. (That avoid to make errors, because you have to test the function only one time)
    // 2) if you have a well-defined set of inputs and outputs => make a function.
    // 3) A function perform only ONE task (for example, calculate a value). Then, it's to the programmer to decide what to do with the returned value.
    // 4) When a function become to long => split it into multiples sub-functions. (That is called "refactoring")

    // FORWARD DECLARATIONS AND DEFENITIONS
    // We can simply put the function at the end of the main function : it will make an error. To bypass this problem, there are 2 solutions :
    // 1) Reorder the function definition : We can place the functions before main, so when we call them, they're already declared
    // 2) Use a forward declaration : the best methode ! We create a prototype function before main, and then place the functions after main, in the
    // order we want ! It's useful because even if 2 functions call each other (the case where reordering won't help), they can work in any order.
     
    beta(); // We call a function, wich will call another function gamma. This is possible beacause we use prototypes

    // Why use forward declaration ? Sometimes, the functions are situated in an other code file, so this is the only way to use these functions. Also,
    // we can define our functions in an order-agnostig manner (indépendante de l'ordre).
    // Nomenclature :
    // Declaration of a function : it is used to tell the program that the function exist (the declaration = prototype). It's placed int he header file
    // or in the source code.
    // Definition : It's a declaration which contains also the body of the function. It's situated in the program. His presence is obligatory. So we can
    // say that a definition is a declaration, but not vice versa.

    // The One Definition Rule (ODR) : Each function, variable, type or template can be declared only once in a given scope, within a file or a program.
    // Example :
    /*
    int x{};
    int x{5};   // ODR violation : the variable x can be defined only once in his scope
    */

    // Speacial cases :
    // C++ supports a feature called "function overloading". That means that 2 functions may have the same identifier as long as they have a different
    // number of parameters.
    // Also, the names of the parameters can be different from the names of parameters of the definition (as long as the type is precised, and they
    // are the same number). The parameters in the forward declaration can even be removed. Example

    std::cout << "5 - 9 = " << minus(5, 9) << "\n";    // We call here the function minus with 2 parameters. The other one is ignored because it has a 
                                                    // different number of parameters.

    // PROGRAMS WITH MULTIPLES FILES
    // We can also use functions in other files. But when we want to do so, we must make a forward declaration before main. Otherwise, it will occur
    // an error. NOTE : the files of a program are compiled separatly, and one file doesn't know about the content of the other. That means that we
    // must every time rewrite the libraries and create new variables again. That's why we create a forward declaration for a function in another file.

    std::cout << "The multiplication of 7 times 8 = " << multiply(7, 8) << "\n";    // We call a function located in another file

    int left{ get_integer() };
    int right{ get_integer() };
    std::cout << left << " - " << right << " = " << left - right << "\n";

    // NAMING COLLISIONS AND INTRO TO NAMESPACES
    // If we create 2 (or more) identical functions (or global variables) in several files, or in the same file, it will result in an error, due to the
    // naming collision. (2 files can compile, but during the linkage, the linker will report an error)
    // The difference between scopes and namespaces :
    /*
                        |                     Scopes                                    |                           namespaces
        -----------------------------------------------------------------------------------------------------------------------------------------------
        Purpose:        | Defines visibility of variables within blocks                 | Organizes and groups identifiers to prevent naming conflicts
        -----------------------------------------------------------------------------------------------------------------------------------------------
        Lifetime:       | Depends on block execution                                    | Exists throughout program execution
        -----------------------------------------------------------------------------------------------------------------------------------------------
        Accesibility:   | Restricted to the block                                       | Can be accessed with "namespace::" qualifier
        -----------------------------------------------------------------------------------------------------------------------------------------------
    */
    /*  So a namspace provides another type of scope region (called namespace scope) that allows you to declare or defines names inside for the purpose
    *   of disambiguation (homonimie). Namespaces may contain only declarations and defenitions. Statements are allowed only if they are a part of the
    *   declaration.
    */

    // INTRODUCTION TO THE PREPROCESSOR
    /*  A preprocessor is a program which process before the compiler, and which translate the code into a "translation unit". In fact, what it does is 
    *   fairly uninteresting, but it has an important role : it processes #include directives.
    *   A directive is an instruction that start with a #, and end with a newline. It performs certain text manipulation tasks.
    *   The include directive replaces himself with the included file. When the the included contents were preprocessed, it's the turn of the rest of 
    *   the file.
    *   #define directive can be used to create a macro, which is a rule that defines how input text is converted into replacement output text. There
    *   are two types:
    *   - Function-like macro : act like a function, but is considered unsafe, and functions can do everything it can.
    *   - Object-like macro : used to manipulate the code in the file. The identifier for a macro is the same as for a normal identifier.
    *       #define IDENTIFIER                      =>  used for conditional compilation (works like a comment)
    *       #define IDENTIFIER text_substitution    =>  when we occur the identifier in the file, it's replaced with the text_substition
    *   Example:
    */
    std::cout << "The name of my cat is : " << NAME << "\n";    //Name will be replaces with the text 
    /*  However, it's better not to use the substitution text macros. But we can use conditional macros : They allow us to "comment" a part of code, or
    *   not (that depends on the condition), even if there's already comments (what would be impossible if we use "slash-star" comment). Examples :
    */ 
#ifdef CAT                                          // This condition checks if there is a directive named "CAT". If it's the case, the code is executed
    std::cout << "Here is a cat directive" << "\n"; // This text will be print because there is a directive at the beggining of the program.
#endif                                              // The end of the condition                                        
#ifdef DOG
    std::cout << "Here is a dog directive" << "\n"; // This text won't be print, because there isn't any directive named "DOG".
#endif
#ifndef NOT                                         // The opposite of #ifdef, executes code if there isn't any directive of this identifier
    std::cout << "I'm printed !" << "\n";           
#endif
#if 1                                            // Executes code every time
    std::cout << "I'm also executed !!!" << "\n";
#endif
#if 0                                            // Never executes the code. So it's a general comment, which can contain normal comments
    std::cout << "But I'm not :(" << "\n";
#endif
#ifdef FROM_FAR                                  // We can also include directives from other files by writing #include "name_file.cpp"
    std::cout << "I'm from another file !" << "\n";
#endif

    //  HEADER FILE
    /*  A header file is used to propagnate a bunch (un tas) of related (associé) forward declarations into a code file. By this way, we can avoid to 
    *   write manually each forward declaration of a function. So in the header file we write ONLY the forward declaration of a function, and then we
    *   include the directive #include "header.h", in each file we need (the main file, and the file containing the function). We can't put the definition
    *   of a function in the header, because it violates the "One Definition Rule", ODR (it copies the definition 2 times, in different files).
    */
    std::cout << "The addition with a header of 5+45 : " << add2(5, 45) << "\n";    // We use a header file, to use a function without forw. declaration

    /*  Best practise:
    *       - A header may contain an other header if it need.
    *       - Each file should have a specific job, as idependant as possible (so don't include headers, which contain other headers, use a header aside)
    *       - Gives a header file the same name as the file the it's associated with.
    *       - Only #include what you need (implicit headers)
    *       - DON'T INCLUDE CPP FILES !!! (can occur ODR errors)
    */ 

    //  HEADER GUARDS
    /*  The header guards are placed at the beggining of the header files. They are designed to ensure that the contents won't be duplicated from many
    *   headers. Duplicate only declarations are fine, but when it's unevitable, the header guards will help us very much. But header guards do not
    *   prevent a header from being included once into different code files. If we have a function in the header guard, which is used in a .cpp, and in
    *   main, it will occur a problem, because the function from the header was copied 2 times. The best way to work around this issue is simply put the
    *   function in the .cpp file.
    *   Also, instead of using " #ifndef ", it's common to use " #progma " once in the modern C++.
    */
    std::cout << "Division of 10/5 = " << divide(10 , 5) << "\n";

    //  HOW TO DESIGN TOUR FIRST PROGRAMS
    /*  
    *   1) Define your goal (like a short introduction to a user who will use your program).
    *   2) Define requirements(exigences) (what the program will do?).
    *   3) Define your tools, targets, and backup plan(plan de sauvegarde). It's important to back up the code, a cloud is a good solution (like github)
    *   4) Make a list which subdivides big tasks into smallers (clean a house => clean the kitchen, the bathroom, ...).
    *   5) Figure out the sequence of events
    *   6) Implementation :
    *       step 1 => Outlining your main function (write all the functions in comments).
    *       step 2 => implement each function (define the func. prototype, write the function, test the func.).
    *       step 3 => Final testing
    *   Advices :
    *       1) keep your programs simple to start (make them as simple as possible)
    *       2) Add features over time (when the simple program is done, you can feature it)
    *       3) Focus on one area at a time (work only with 1 task)
    *       4) test each piece of code as you go
    *       5) Don't invest in perfecting early code (you may loose it while you're changing the code)
    *       6) Optimize for maintainability, not for performance (use best prectices and adequate tools, with a good code architecture)
    */
    return 0;
}

// This function, declared previously, calls the other function
void beta()
{
    std::cout << "In beta" << "\n";
    gamma();
}

// This function, declared previously, is called by the function beta
void gamma()
{
    std::cout << "In gamma" << "\n";
}

// This function has the same name, but it's considered different, because it has a different number of parameters.
int minus(int x, int y, int z)
{
    return x - y - z;
}

int minus(int x, int y)
{
    return x - y;
}