#include"headerfile.h"
extern int pid, status;
extern struct list *head;
void execute_internal_commands(char *input_str)
{
	char *path,*backup_path;
	//exit,pwd,cd
	
	if(strncmp("exit",input_str,4)==0)
	{
		exit(0);
	}

	//pwd,to print present working directory
	if(strncmp("pwd",input_str,3)==0)
	{
		system("pwd");
	}

	//cd
	if(strncmp("cd",input_str,2)==0)
        {
                path = strtok(input_str," ");

		while(path !=NULL)
		{
			backup_path = path;
			path = strtok(NULL," ");
		}
		chdir(backup_path);
        }

	if(strcmp(input_str, "echo $$") == 0)
        {
                printf("%d\n", getpid());
        }

        if(strcmp(input_str, "echo $?") == 0)
        {
                printf("%d\n", WEXITSTATUS(status));
        }

        if(strcmp(input_str, "echo $SHELL") == 0)
        {
                char *value = getenv("SHELL");

                if(value != NULL)
                {
                        printf("%s\n", value);
                }
                else
                {
                        printf("No SHELL is Found!\n");
                }
        }

        if(strcmp(input_str, "jobs") == 0)
        {
                print_list();
        }

        if(strcmp(input_str, "fg") == 0)
        {
                kill(pid, SIGCONT);
                waitpid(pid, &status, WUNTRACED);
                delete_first();
        }

        if(strcmp(input_str, "bg") == 0)
        {
                signal(SIGCHLD, signal_handler);
                kill(pid, SIGCONT);
        }
}
