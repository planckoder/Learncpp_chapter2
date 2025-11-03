#include <iostream>
// When we compile an othe file, it's important to rewrite the libraries we need, because it can't remember the libraries wroten in the main file

// To create a new file :
// 1) Go to the solution explorer (at the right of the screen)
// 2) Right-click on the progrma, where we want to add a file
// 3) Select "add", and then "New item"
// 4) In the window that has just opened, choose "C++ file (.cpp)"

// It is possible to create a prototype in another file than the main !
void write();

// It's the definition of the function used in the file "Chapter2.cpp". It is declared in this file
int multiply(int a, int b)
{
	return a * b;
}

// A function which ask the user to enter an integer
int get_integer()
{
	int get{};
	write();
	std::cin >> get;
	return get;
}

// This function is declared at the beggining of the file. It is called int the function "get_integer()"
void write()
{
	std::cout << "Enter an integer for substraction : ";
}