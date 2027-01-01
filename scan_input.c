#include "shell.h"
int pid;
char *external_cmd[152];
extern char prompt[];
extern char input_str[];
int status;

//-----------------------------------------------------------------------------------------------------------//
void signal_handler(int signum)
{
    if(signum == SIGINT && pid == 0)
    {
        printf("\n");
        display_prompt(prompt);
        fflush(stdout);
    }
    /*else if(signum == SIGTSTP)
    {
        if(pid > 0)
        {
            printf("\n[%d] stopped          %s\n",job_id,input_string);
            insert_jobs_cmds(pid,input_string);
            job_id++;
        }

    }
    else if(signum == SIGCHLD)
    {
        int child_pid;
        while((child_pid = waitpid(-1, &status, WNOHANG)) > 0)
        {
            stopped_jobs *temp = head;
            while(temp != NULL)
            {
                if(temp->pid == child_pid)
                {
                    if(WIFEXITED(status) || WIFSIGNALED(status))
                    {
                        temp->status = DONE;
                    }
                    break;
                }
                temp = temp->next;
            }
        }
    }*/
}
//-----------------------------------------------------------------------------------------------------------//

void scan_input(char *prompt, char *input_str)
{
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, SIG_IGN);

    extract_external_commands(external_cmd);

    while(1)
    {
        display_prompt(prompt);

        if(scanf(" %[^\n]", input_str) != 1)
            continue;

        if(strncmp(input_str, "PS1=", 4) == 0)
        {
            if(strchr(input_str, ' ') != NULL)
            {
                printf("Error: ");
                continue;
            }

            strcpy(prompt, input_str + 4);
        }
        else
        {
            char *cmd = get_command(input_str);

            if(cmd == NULL)
            {
                printf("NO COMMANDS\n");
                continue;
            }

            if(strcmp(cmd, "clear") == 0)
            {
                system(cmd);
                free(cmd);
                continue;
            }

            int ret = check_command_type(cmd);

            if(ret == BUILTIN)
            {
                execute_internal_commands(input_str);
            }
            else if(ret == EXTERNAL)
            {
                pid = fork();

                if(pid > 0)
                {
                    int child_ret;

                    child_ret = waitpid(pid, &status, WUNTRACED);

                    if(child_ret > 0 && WIFSTOPPED(status))
                    {
                        insert_stopped_jobs(pid, input_str);
                    }
                }
                else if(pid == 0)
                {
                    signal(SIGINT, SIG_DFL);
                    signal(SIGTSTP, SIG_DFL);

                    execute_external_commands(input_str);
                    exit(1);
                }
            }
            else
            {
                printf("NO COMMANDS\n");
            }

            free(cmd);
        }

        pid = 0;
    }
}
