#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

#define MAX_TOKENS 128
#define MAX_TOKEN_LEN 1024

char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
int num_tokens = 0;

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

int tokenize(char *line, char tokens[][MAX_TOKEN_LEN]) {
    int num_tokens = 0;
    int i = 0;  // index into line

    while (line[i] != '\0') {
        // skip whitespace
        while (line[i] == ' ' || line[i] == '\t') {
            i++;
        }

        if (line[i] == '\0') {
            break;  // reached end after skipping whitespace
        }

        // TODO: handle special tokens <, >, >>, |
        if (line[i] == '<' || line[i] == '>' || line[i] == '|') {
    if (line[i] == '>' && line[i+1] == '>') {
        // it's ">>" — a 2-character token
        strcpy(tokens[num_tokens], ">>");
        i += 2;
    } else {
        // it's "<", ">", or "|" — a 1-character token
        tokens[num_tokens][0] = line[i];
        tokens[num_tokens][1] = '\0';
        i += 1;
    }
    num_tokens++;
    continue;  // skip the word-handling code below
}
        // TODO: handle regular word tokens
        int start = i;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' 
       && line[i] != '<' && line[i] != '>' && line[i] != '|') {
    i++;
    }
        int len = i - start;
        strncpy(tokens[num_tokens], line + start, len);
        tokens[num_tokens][len] = '\0';
        num_tokens++;

    }

    return num_tokens;  // caller will know how many tokens were found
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
            buf[pos] = '\0';

            char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
            int num_tokens = tokenize(buf, tokens);

            for (int j = 0; j < num_tokens; j++) {
                printf("Token %d: [%s]\n", j, tokens[j]);
            }

            pos = 0;
            need_prompt = 1;
        } else {
            buf[pos++] = c;
        }

    }
    if(interactive){
        printf("Exiting my shell.\n");
    }
    return 0; //program exited successfully
}

