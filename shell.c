#include <stdio.h>
#include <string.h>

int main() {
    char input[100];

    while (1) {
        printf("shell> ");

        fgets(input, sizeof(input), stdin);

        input[strcspn(input, "\n")] = 0; 

        if (strncmp(input, "echo", 4) == 0 && (input[4] == ' ' || input[4] == '\0')) {
        printf("%s\n", input + 5);
         } else if (strncmp(input, "exit", 4) == 0) {
            break;
         } else {
            printf("Unknown command: %s\n", input);
         }
    }

    return 0;
}