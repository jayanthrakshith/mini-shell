#include"headerfile.h"

void echo(char *input_str,int status)
{
	//echo $?
	//echo $$
	//echo $SHELL
	
	//to get exit status
	if(strncmp("echo $?",input_str,7)==0)
	{
		printf("%d\n",status);
	}
	//pid of minishell
	if(strncmp("echo $$",input_str,7)==0)
        {
                printf("%d\n",getpid());
        }
	//to print executable path of the shell
        if(strncmp("echo $SHELL",input_str,11)==0)
        {
		//print the present working directory
                system("pwd");
        }
}
