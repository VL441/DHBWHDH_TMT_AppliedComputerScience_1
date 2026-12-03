//============================================================================
// Name        : demo_x86.cpp
// Author      : 
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================

#include <stdio.h>

// #include<data.h>

int main(int argc, char** argv) {
	printf("Arg count: %d \n", argc);
	printf("Arg pointer: %s \n", *argv);

    // * int variant: for (int i = 0; i < argc; argv++, i++) {
    // * ptr variant: for (int i = 0; *argv != 0; argv++, i++) {
    for (int i = 0; *argv != 0  ; argv++, i++) {
            printf("Arg %d = <%s> \n", i, *argv);
    }

	// Data d = {10};
	// printf("Data element:: %f \n", d.var1);

	return 0;
}
