#pragma once

#include <stdio.h>
#include <stdlib.h>
#define LINE_SIZE 1000
char line[LINE_SIZE];
int length_to_space(char *s) {
    char *i = s;
    while (*i != ' ' && *i != '\0') {
        i++;
    }
    return i - s;
}
char *split_space(int index) {
    char *pointer = line;
    int counted = 1;
    while (*pointer != '\0') {
        if (*pointer == ' ') {
            if (counted == index) {
                int new_size = length_to_space(++pointer);
                char *word = (char *)malloc(new_size + 1);// dynamically allocate memory
                for (int i = 0; i < new_size; i++) {
                    word[i] = pointer[i];
                }
                word[new_size] = '\0';// char to end of the string '\0'
                return word;// return should be out of the loop
            }
            counted++;
        }
        pointer++;
    }
    return 0;
}

// Totally not ripped off stackoverflow /s
