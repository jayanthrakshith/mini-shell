#include"headerfile.h"
char input_str[50];
char promt[25] = "minishell$:";
int main()
{
	//to clear the output screen
	system("clear");

	//scan input function
	scan_input(promt,input_str);
}
