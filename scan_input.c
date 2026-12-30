#include "shell.h"
int pid;
char *external_cmd[152];
extern char prompt[];
extern char input_str[];
int status;
//-----------------------------------------------------------------------------------------------------------//
void display_prompt(char *prompt)
{
    char pwd_buff[50];
	getcwd(pwd_buff,50);
    printf(ANSI_COLOR_GREEN "%s~" ANSI_COLOR_RESET,prompt);
    printf(ANSI_COLOR_BLUE "%s" ANSI_COLOR_RESET,pwd_buff);
    printf("$ ");
}
//-----------------------------------------------------------------------------------------------------------//
void signal_handler(int signum)
{
    if(signum == SIGINT && pid == 0)
    {
        printf("\n");
        display_prompt(prompt);
        fflush(stdout);
    }
    else if(signum == SIGTSTP)
    {
        if(pid>0)
        {
            insert_stopped_jobs(pid,input_str);
        }
    }
    else if(signum == SIGCHLD)
    {
    }
}
//-----------------------------------------------------------------------------------------------------------//
void scan_input(char *prompt,char *input_str)
{
    signal(SIGINT,signal_handler);
    signal(SIGTSTP,signal_handler);
    extract_external_commands(external_cmd);
    while(1)
    {
        display_prompt(prompt);
        scanf(" %[^\n]",input_str);

        if(strncmp(input_str,"PS1=",4)==0)
        {
            if(strchr(input_str,' ')!=NULL)
            {
                printf("Error: ");
                continue;
            }
            strcpy(prompt,input_str+4);
        }
        else
        {
            char *cmd=get_command(input_str);
            if(strcmp(cmd,"clear")==0)
            {
                system(cmd);
                continue;
            }
            int ret=check_command_type(cmd);
            if(ret == BUILTIN)
            {
                execute_internal_commands(input_str);
            }
            else if(ret == EXTERNAL)
            {
                pid=fork();
                if (pid>0)
                {
                    waitpid(pid,&status,WUNTRACED);
                }
                else if (pid==0)
                {
                    signal(SIGINT,SIG_DFL);
                    signal(SIGTSTP,SIG_DFL);
                    execute_external_commands(input_str);
                }
            }
            else
            {
                printf("NO COMMANDS\n");
            }
        }
        pid=0;
    }
}
//-----------------------------------------------------------------------------------------------------------//
