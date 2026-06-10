#include"headerfile.h"
extern char promt[25];
int pid, status;
struct list *head;
void scan_input(char *promt,char *input_str)
{
	char *command;
	int command_type,status,ret_status;
        
	//register the signal
	signal(SIGINT,signal_handler);
	while(1)
	{
	    //to display promt
	    printf(ANSI_COLOR_RED "%s" ANSI_COLOR_RESET,promt);
	    fflush(stdout);
	    //scan input
	    scanf("%[^\n]",input_str);
	    //clear input buffer
	    getchar();

	    if(!(strncmp("PS1=",input_str,4)))
	    {
		    if(input_str[4]!= ' ')
		    {
			    strcpy(promt,&input_str[4]);
			    //fflush the input string
			    memset(input_str,'\0',50);
			    continue;
		    }
	    }
	    else
	    {
	    	//to grt command;
	    	command = get_command(input_str);


	    	//check the command is internal or external
	    	command_type = check_command_type(command);
	    	//printf("the command type is %d\n",command_type);
	    
	    	if(command_type == BUILTIN)
	    	{
			    execute_internal_commands(input_str);
	    	}
	    	else if(command_type == EXTERNAL)
	    	{
		    pid = fork();
		    if(pid == -1)
		    {
			    perror("fork");
			    exit(1);
		    }

		    if(pid == 0)
                    {
                     // Child process
                            signal(SIGINT, SIG_DFL);
                            signal(SIGTSTP, SIG_DFL);

                            char *argv[20];
                            int i = 0;

                            char *token = strtok(input_str, " ");

                            while(token != NULL)
                            {
                                 argv[i++] = token;
                                 token = strtok(NULL, " ");
                            }

                            argv[i] = NULL;

                            execvp(argv[0], argv);

                            perror("exec");
                             exit(1);
                     }
                     else if(pid > 0)
                     {
                      // Parent process

                          waitpid(pid, &status, WUNTRACED);
			  /*
                          if(WIFEXITED(status))
                          {
                                printf("child with pid : %d terminated normally\n", pid);
                                pid = 0;
                          }
                          else if(WIFSIGNALED(status))
                          {
                                 printf("child with pid : %d terminated by signal %d\n",pid, WTERMSIG(status));
                                 pid = 0;
                          }
                          else if(WIFSTOPPED(status))
                          {
                                 printf("child with pid : %d stopped by signal %d\n",
                                 pid, WSTOPSIG(status));
				 insert_first(pid, input_str);

                                // DO NOT set pid = 0 if you want future fg support
                                pid = 0;  // for now simple design
                           }
			   */
                      }
            }
	    else if(command_type == NO_COMMAND)
	    {
		    printf("Error : no command passed!\n");
	    }
	    else
	    {
		    printf("Error : Wrong command passed!\n");
	    }
	    
	    //clear the input string for next iteration
	    memset(input_str,'\0',25);
	    }
	
	}
}
void insert_first(int pid, char *cmd)
{
        struct list *new = malloc(sizeof(struct list));

        if (new == NULL)
        {
                printf("Memory allocation failed\n");
                return;
        }

        new->pid = pid;
        strcpy(new->command, cmd);

        new->link = head;
        head = new;

        printf("[%d] %s\n", pid, cmd);
}


//to print the linked list for a jobs (internal command)
void print_list()
{
        if (head == NULL)
        {
                return;
        }

        struct list *temp = head;


        while (temp != NULL)
        {
                printf("[%d]  Command: %s\n",
                        temp->pid,
                        temp->command);

                temp = temp->link;
        }
}

void delete_first()
{
        if (head == NULL)
        {
                return;
        }

        struct list *temp = head;

        printf("[%d] %s\n", temp->pid, temp->command);

        head = head->link;
        free(temp);
}
