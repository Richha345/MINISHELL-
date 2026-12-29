#include<stdio.h>
#include "shell.h"
//========================================================================//
char prompt[]="minishell:";
char input_str[25];
int main()
{
    system("clear");
    //printf("%s",prompt);
    scan_input(prompt,input_str);
}
//=========================================================================//