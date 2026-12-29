#include "shell.h"
/*builtin commands*/
	char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};

//============================================================================================================================//
void extract_external_commands(char *external_cmd[])
{
	//step 1: open a file in read mode and read till \n
	//step 2: take a length of a first command
	//step 3: allocate a col memory based on the length
	//step 4: store the cmd[] in external_cmd[][]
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
//=============================================================================================================//
char *get_command(char *input_str)
{
	char buff[50];
	sscanf(input_str,"%s",buff);
	char *command=malloc(strlen(buff)+1);
	strcpy(command,buff);
	return command;
}
//================================================================================================================//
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
//===============================================================================================================//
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
	/*4>echo $$
	5>echo $?
	6>echo $SHELL
	7>jobs
	8>fg
	9>bg*/

	//check the input_str contains echo$$ or not
	//if it is echo $$

		getpid();
	//check the input_str contains echo $? or not
	//if it is echo $?

		WEXITSTATUS(&status);
	//check the input_str contains echo $SHELL or not
	//if is echo $SHELL

		printf->getenv("shell");

	//check the input_str contains jobs or not
	//if it is jobs

		print_list();
	//check the input_str contains fg or not
	//if it is fg

		kill(head -> pid, SIGCONT);
		waitpid(head -> pid, &status, WUNTRACED);
		delete_first();

	//check the input_str contains bg or not
	//if it is bg

		kill(haed-> pid, SIGCONT);
		signal(SIGCHILD,signal_handler);
		delete_first();

}
//========================================================================================================//
void execute_external_commands(char *input_str)
{
	// //convert input string 1d array to 2d array
	// //check the pipe is present or not
	// //pipe is not present
	// execvp(arr[0],arr);
	// //pipe is present
	// write a npipe logic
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
//=======================================================================================================//