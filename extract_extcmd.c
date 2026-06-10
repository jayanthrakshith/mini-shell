#include"headerfile.h"

void extract_external_commands(char **external_commands)
{
	int fd,i,j;
	char buffer[25] = {'\0'};
	char ch;
	//open the file in read mode
	fd = open("extcmd.txt",O_RDONLY);
	if(fd == -1)
	{
		perror("open");
		exit(1);
	}
	//read command one by one
	i=0,j=0;
	while(read(fd,&ch,1)>0)
	{
		if(ch != '\n')
		{
			buffer[i++] = ch;//bash
		}
		else
		{
			//allocate sufficient memory
			external_commands[j] = calloc(strlen(buffer)+1,sizeof(char));
			//copy the contents
			strcpy(external_commands[j++],buffer);
			//append the null char at end
			external_commands[j] = '\0';
			//clear buffer
			memset(buffer,'\0',25);
                       //re - initialize
			i=0;
		}
	}
}


