
#ifndef EGORZAKIROVLAB3_FILE_H
#define EGORZAKIROVLAB3_FILE_H
#include "../stack/stack.h"

bool WriteFile(char *fileName, Stack *s, char *mode);
// mode - "r", "w", "a" - добавление в конец файла, r+, w+, a+

bool ReadFile(char *fileName);

#endif //EGORZAKIROVLAB3_FILE_H
