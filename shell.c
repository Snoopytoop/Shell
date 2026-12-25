#include <stdio.h>
#include <string.h>
#include <limits.h> 
#include <unistd.h>

/* 

FULL LIST:

exit - Y
echo - Y
pwd - Y
cd 
ls
mkdir
rmdir
touch
cat
clear
help
rm
cp
mv
head
tail
wc
grep
history
whoami
find
which
date
sleep
chmod
sort
uniq
less
more
file
basename
dirname
env
printenv
export
unset
alias
unalias
kill
ps
uptime
hostname
id
du
df
ln
tar
gzip
gunzip
uname

*/

// function for echo command
void echoCommand(char input[]) {
   printf("%s\n", input + 5);
}

// function for pwd command
void pwdCommand() {
   char cwd[PATH_MAX];
   getcwd(cwd, sizeof(cwd));
   printf("%s\n", cwd);
}

// function for unknown command
void unknownCommand(char input[]) {
   printf("Unknown command: %s\n", input);
}

// function to seclect and execute command
void selectCommand(char input[]) {

   int firstSpacePos = strcspn(input, " ");

   char command[firstSpacePos + 1];

   strncpy(command, input, firstSpacePos);

   command[firstSpacePos] = '\0';

   char *commandNames[] = {"echo", "pwd"};

   void (*commands[])(char[]) = {
      echoCommand, pwdCommand
   };

   int commandSize = sizeof(commandNames) / sizeof(commandNames[0]);
   
   for (int i = 0; i < commandSize; i++) {
      if (strcmp(command, commandNames[i]) == 0) {
         commands[i](input);
         return;
      }
   }

   unknownCommand(input);

}


// main function
int main() {
    char input[100];

    while (1) {
        printf("shell> ");

        // reads text from input
        fgets(input, sizeof(input), stdin);

        input[strcspn(input, "\n")] = '\0'; 

        if (strncmp(input, "exit", 4) == 0) {
            break;
         } else {
            selectCommand(input);
         }
    }

    return 0;
}