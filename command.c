#include"headerfile.h"
 /*List of builtin commands*/
	char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", "jobs", "fg", "bg", NULL};

//extract the command until a space is encountered
char *get_command(char *input_str)
{
	//to fetch and return the first word in the input string(command)
        static char cmd[50];
        int j = 0;
        for(int i=0; input_str[i] != '\0'; i++)
        {
                if(input_str[i] == ' ')
                {
                        break;
                }
                cmd[j++] = input_str[i];
        }
        cmd[j] = '\0';
        return cmd;//to return the command
}
