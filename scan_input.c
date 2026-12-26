#include "shell.h"
int pid;
char *external_cmd[152];
extern char *prompt;
/*void signal_handler(int signum)
{
    // if(signum == SIGINT)
    // {
    //     if -> pid==0
    //         printf("%s",prompt);
    // }
    // else if(signum == SIGTSTP)
    // {
    //     if -> pid==0
    //         printf("%s",prompt);
    // }
}*/
void scan_input(char *prompt,char *input_str)
{
    // signal(SIGINT,signal_handler);
    // signal(SIGTSTP,signal_handler);
    extract_external_commands(external_cmd);
    // for(int i=0;external_cmd[i]!=NULL;i++)
    // {
    //     printf("%s\n",external_cmd[i]);
    // }
    while(1)
    {
        printf("%s",prompt);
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
                //logic for external cmd
                pid=fork();
                if (pid>0)
                {
                    wait(NULL);
                }
                else if (pid==0)
                {
                    // signal(SIGINT,SIG_DFL);
                    // signal(SIGTSTP,SIG_DFL);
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
