#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

void print_prompt() {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) == NULL) { //fills buffer with the current directory path, returns NULL on error
        perror("getcwd");
        return;
    }

    char *home = getenv("HOME"); //returns a pointer to the string value of the HOME environment variable

    if (home != NULL && strncmp(cwd, home, strlen(home)) == 0) {
        // cwd starts with home directory
        printf("~%s$ ", cwd + strlen(home)); //cwd + strlen(home) is pointer arithmetic — it moves the starting point of the string forward by however many characters are in home, effectively giving you "everything in cwd after the home-directory prefix."
    } else {
        printf("%s$ ", cwd);
    }

    fflush(stdout);
}

int main(int argc, char *argv[]){
    int fd = STDIN_FILENO; //deafult, read from stdin
    if(argc > 1){
        fd = open(argv[1], O_RDONLY);
        if(fd < 0){
            perror("open");
            exit(EXIT_FAILURE);
        }
    }
    int interactive = isatty(fd); //checks if fd is connected to a terminal
    char buf[1024]; //buffer for reading the command line 
    int pos = 0; //how many characters we stored in buf so far (tracks curr pos/index in buffer)

    if(interactive){
        printf("Welcome to my shell!\n");
    }
    int need_prompt = 1;   // true = we're starting a new command, should print prompt

    while (1){
        if (interactive && need_prompt) {
        print_prompt();
        need_prompt = 0;   // don't print again until this command is done

    }
        char c; //to hold whatever byte we need
        ssize_t n = read(fd, &c, 1); //read from file descriptor fd, put the result into the memory address &c, and read at most 1 byte. n stores how many were actually read (ssize_t)
        if(n <= 0){
            //end of file
            break;
        } if(c == '\n'){ //checks if the character we read is a newline
            buf[pos] = '\0'; //at whatever position we're currently at in the buffer, mark the end of the string here
            printf("Got command: %s\n", buf);
            pos = 0;
            need_prompt = 1;   // command finished — due for a new prompt next time

        } else {
            buf[pos++] = c;
        }

    }
    if(interactive){
        printf("Exiting my shell.\n");
    }
    return 0; //program exited successfully
}

