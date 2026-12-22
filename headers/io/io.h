
#ifndef EGORZAKIROVLAB3_IO_H
#define EGORZAKIROVLAB3_IO_H
#include <stdio.h>

#include "stack.h"

bool ReadStack(Stack *s,  FILE *stream);
void PrintStack(Stack *s);
bool WriteStack(Stack *s, FILE *stream);
#endif //EGORZAKIROVLAB3_IO_H
