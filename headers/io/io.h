//
// Created by Ilya Atmazhitov on 11.12.2026.
//

#ifndef EGORZAKIROVLAB3_IO_H
#define EGORZAKIROVLAB3_IO_H
#include <stdio.h>

#include "stack.h"

bool ReadStack(Stack *s,  FILE *stream);
void PrintStack(Stack *s);

#endif //EGORZAKIROVLAB3_IO_H
