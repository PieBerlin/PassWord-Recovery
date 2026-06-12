/* pw.h */
#define _XOPEN_SOURCE //Needed for crypt declaration
#define _GNU_SOURCE
#include <needle.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <assert.h>
#include <errno.h>
#include <string.h>
#include <crypt.h>

#define Salt "$y$j9T$"
#define Chars "abcdefghijklmnopqrstuvwxyz0123456789" // characters to try when making the password combination
#define Size 6
#define TestPasswd "aaaaa8"

void threadmain(int16);
char *generate(char, char *);
char *pwencrypt(char *);
int main(int, char **);