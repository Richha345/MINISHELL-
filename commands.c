#include "shell.h"
/*builtin commands*/
	char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help","jobs","fg", "bg", NULL};

//-----------------------------------------------------------------------------------------------------------//
stopped_jobs *head=NULL;
stopped_jobs *tail=NULL;

extern int status;
int job_id=0;

//-----------------------------------------------------------------------------------------------------------//

void display_prompt(char *prompt)
{
	char curr_directory[50];
		getcwd(curr_directory,50);
        printf(ANSI_COLOR_GREEN "%s~" ANSI_COLOR_RESET,prompt);
        printf(ANSI_COLOR_BLUE "%s" ANSI_COLOR_RESET,curr_directory);
        printf("$ ");
}

//-----------------------------------------------------------------------------------------------------------//
void extract_external_commands(char *external_cmd[])
{
	int fd=open("external_cmd.txt",O_RDONLY);
	char ch,buff[50];
	int i=0,j=0;
	while(read(fd,&ch,1)==1)
	{
		if(ch=='\n')
		{
			buff[i]='\0';
			external_cmd[j]=malloc(strlen(buff)+1);
			strcpy(external_cmd[j],buff);
			i=0;
			j++;
		}
		else
		{
			buff[i++]=ch;
		}
	}
	if(i>0)
	{
		buff[i]='\0';
		external_cmd[j]=malloc(strlen(buff)+1);
		strcpy(external_cmd[j],buff);
		j++;		
	}
	external_cmd[j]=NULL;
}
//-----------------------------------------------------------------------------------------------------------//
char *get_command(char *input_str)
{
	char buff[50];
	sscanf(input_str,"%s",buff);
	char *command=malloc(strlen(buff)+1);
	strcpy(command,buff);
	return command;
}
//-----------------------------------------------------------------------------------------------------------//
int check_command_type(char *cmd)
{
	for(int i=0;builtins[i]!=NULL;i++)
	{
		if(strcmp(cmd,builtins[i])==0)
		{
			return BUILTIN;
		}
	}
	extern char *external_cmd[];
	for(int i=0;external_cmd[i]!=NULL;i++)
	{
		if(strcmp(cmd,external_cmd[i])==0)
		{
			return EXTERNAL;
		}
	}
	return NO_COMMAND;
}
//-----------------------------------------------------------------------------------------------------------//
void execute_internal_commands(char *input_str)
{
	if(strncmp(input_str,"cd ",3)==0)
	{
		chdir(input_str+3);
	}
	else if(strcmp(input_str,"pwd")==0)
	{
		char buff[50];
		getcwd(buff,50);
		printf("%s\n",buff);
	}
	else if(strcmp(input_str,"exit")==0)
	{
		exit(0);
	}
	else if(strcmp(input_str,"echo $$")==0)
	{
		printf("%d\n",getpid());
	}
	else if(strcmp(input_str,"echo $?")==0)
	{
		printf("%d\n",WEXITSTATUS(status));
	}
	else if(strcmp(input_str,"echo $SHELL")==0)
	{
		printf("%s\n",getenv("SHELL"));
	}
	else if(strcmp(input_str,"jobs")==0)
	{
		display_stopped_jobs();
	}
	else if(strcmp(input_str,"fg")==0)
	{
		if(tail == NULL)
		{
			printf("No stopped jobs\n");
			return;
		}

		stopped_jobs *temp = tail;
		printf("%s\n",temp->cmd);
		kill(temp->pid,SIGCONT);
		waitpid(temp->pid,&status,WUNTRACED);

		if(WIFEXITED(status) || WIFSIGNALED(status))
		{
			delete_stopped_jobs(temp);
		}
	}
	else if(strcmp(input_str,"bg")==0)
	{
		if(tail == NULL)
		{
			printf("No stopped jobs\n");
			return;
		}

		stopped_jobs *temp = tail;
		printf("%s &\n",temp->cmd);
		kill(temp->pid,SIGCONT);
	}
}
//-----------------------------------------------------------------------------------------------------------/
void execute_external_commands(char *input_str)
{
	int j=0,argc=0;
	char buff[50],*argv[50];
	for(int i=0;input_str[i]!=0;i++)
	{
		if(input_str[i]==' ')
		{
			buff[j]='\0';
			argv[argc]=malloc(strlen(buff)+1);
			strcpy(argv[argc],buff);
			argc++;
			j=0;
		}
		else
		{
			buff[j++]=input_str[i];
		}
	}
	if(j>0)
	{
		buff[j]='\0';
		argv[argc]=malloc(strlen(buff)+1);
		strcpy(argv[argc],buff);
		argc++;
	}
	argv[argc]=NULL;
	int pipe_flag=0,cmd_size=1,cmd_index[50];
	cmd_index[0]=0;
	for(int i=0;i<argc;i++)
	{
		if(strcmp(argv[i],"|")==0)
		{
			pipe_flag=1;
			argv[i]=NULL;
			cmd_index[cmd_size++]=i+1;
		}
	}
	if(pipe_flag==0)
	{
		execvp(argv[0],argv);
	}
	else
	{
		int stdin = dup(0);
		int stdout = dup(1);
		int fd[2];
		for(int i=0;i<cmd_size;i++)
		{
			if(i<cmd_size-1)
			{
				if(pipe(fd)==-1)
				{
					printf("Unable to create pipe");
					return ;
				}
			}
			int pid=fork();
			if(pid>0)
			{
				if(i<cmd_size-1)
				{
					close(fd[1]);
					dup2(fd[0],0);
					close(fd[0]);
				}
				wait(NULL);
			}
			else if(pid==0)
			{
				if(i<cmd_size-1)
				{
					close(fd[0]);
					dup2(fd[1],1);
				}
				execvp(argv[cmd_index[i]],argv+cmd_index[i]);
			}
		}
		dup2(stdin,0);
		dup2(stdout,1);
		close(stdin);
		close(stdout);
	}
}
//-----------------------------------------------------------------------------------------------------------//
void display_stopped_jobs()
{
	if(head==NULL)
	{
		printf("No stopped jobs\n");
		return;
	}
	stopped_jobs *temp=tail;
	while(temp!=NULL)
	{
		printf("%s\n",temp->cmd);
		temp=temp->prev;
	}
}
//-----------------------------------------------------------------------------------------------------------//
int insert_stopped_jobs(int pid,char *input_str)
{
	stopped_jobs *new_job=malloc(sizeof(stopped_jobs));
	new_job->pid=pid;
	strcpy(new_job->cmd,input_str);
	new_job->next=NULL;
	new_job->prev=NULL;
	if(head==NULL)
	{
		head=new_job;
		tail=new_job;
		return 0;
	}
	head->prev = new_job;
	new_job->next = head;
	head = new_job;
	return 0;
}
//-----------------------------------------------------------------------------------------------------------//
void delete_stopped_jobs(stopped_jobs *temp)
{
    if(temp == NULL)
        return;

    if(temp == head)
        head = temp->next;

    if(temp == tail)
        tail = temp->prev;

    if(temp->prev != NULL)
        temp->prev->next = temp->next;

    if(temp->next != NULL)
        temp->next->prev = temp->prev;

    free(temp);
}
//-----------------------------------------------------------------------------------------------------------//
