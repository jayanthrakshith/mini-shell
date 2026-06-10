#include "headerfile.h"
extern char promt[25];
extern char input_str[];
extern int pid, status;
void signal_handler(int sig_num)
{
        if(sig_num == SIGINT)
        {
		if(pid == 0)
		{
                        printf("\n\033[31m%s\033[0m", promt);
                        fflush(stdout);
		}
		else
		{
			printf("\n");
		}
        }
        else if(sig_num == SIGTSTP)
        {
		if(pid == 0)
		{
			printf("\n\033[31m%s\033[0m", promt);
                        fflush(stdout);
		}
		else if(pid > 0)
		{
                       insert_first(pid, input_str);
		}
        }
	else if(sig_num == SIGCHLD)
	{
		waitpid(pid, &status, WUNTRACED);
		delete_first();
	}
}

