#include <stdio.h>
#include <unistd.h>
//string processing
#include <string.h>
#include <sys/wait.h>

#define MAX_LINE 80 //max command length


int main(void)
{
    char *args[MAX_LINE/2 + 1]; //command line arguments list
    int should_run = 1; //flag to determine exit of program
    char input[MAX_LINE]; //store what user writes

    char history[5][MAX_LINE]; //history list with 5 values 
    int saved_commands = 0;    //total saved commands
    int history_in = 0;        //index of history list that next command is saved in

    while(should_run) {
        printf("osh>");
        fflush(stdout);

        //read line from keyboard
        //stored inside input
        // if input reads null exit loop
        // if user presses enter you read \n not NULL
        if (fgets(input, MAX_LINE, stdin) == NULL) {
            break;
        }

        // save the input before further modification
        // input is then copied for the history command
        char savedinput[MAX_LINE];
        strcpy(savedinput, input);
        // remove the \n for history command processing
        savedinput[strcspn(savedinput, "\n")] = '\0';

        // we read input until we encounter a space or \n (enter)
        // we save this as word
        char *word = strtok(input, " \n");

        //Loop runs as long as the word read is not null
        //loop exits after input read is NULL
        int i = 0;
        while (word != NULL) {
            //we save the word in relevant args entry
            //increment i to save next work in next array element
            args[i] = word;
            i++;
            //continue reading the input
            word = strtok(NULL, " \n");
        }

        //we set the final array in args as NULL
        args[i] = NULL;

        // case of if only enter is pressed
        // if this happens the first element in list will be NULL, so we rerun the while loop
        if (args[0] == NULL) {
            continue;
        }

        // case when exit is pressed
        // we use strcmp to check if the first argument is exit
        // we change the flag and close the loop and hence exit osh
        if (strcmp(args[0], "exit") == 0) {
            should_run = 0;
            continue;
        }

        // when history is called
        if (strcmp(args[0], "history") == 0) {
            
            if (saved_commands == 0) {
                printf("No commands in history.\n");
                continue;
            }

            //index of history that are to be printed
            int print_in = history_in - 1;
            
            //case if history_in is 0 then print_in is -1 so wrap around
            if (print_in == -1) {
                print_in = 4;
            }

            //number of commands to print 
            int print_count;

            //if less than 5 its the same number as savedcommands
            // if more than 5 we set counter to 5 since we only print 5 most recent
            if (saved_commands < 5) {
                print_count = saved_commands;
            } else {
                print_count = 5;
            }

            //print the most reecnt command first
            for (int x = 0; x < print_count; x++) {
                printf("%d %s\n", saved_commands - x, history[print_in]);

                //decrement the print index and wrap around case
                print_in --;
                if (print_in == -1) {
                    print_in = 4;
                }
            }

            continue;
        }

        //case if we get command !!
        if (strcmp(args[0], "!!") == 0){
            //if no prevoius commands
            if (saved_commands == 0){
                printf("No commands in history.\n");
                continue;
            }
            //find the index of last command
            int last_in = history_in - 1;
            if(last_in == -1) {
                last_in = 4;
            }
            //copy the command and print it
            strcpy(savedinput, history[last_in]);
            printf("%s\n", savedinput);

            // We cant have !! in args
            strcpy(input, savedinput);

            //replace args[i] = !! with previous command
            //that way we can run the command before !!
            i = 0;
            word = strtok(input, " \n");

            while (word != NULL) {
                args[i] = word;
                i++;
                word = strtok(NULL, " \n");
            }

            args[i] = NULL;

        }

        //after all the edge cases save the command in relevant history index
        strcpy(history[history_in], savedinput);
        //increment index of history list for next command
        history_in ++;
        //since we only store the recent 5 when the index hits 5 we reset to 0
        if (history_in == 5) {
            history_in = 0;
        }
        //after command is saved we increment the counter
        saved_commands++;


        //flag for if parent should run process in background
        int parentprocess = 0;

        //check for the & in the program using strcmp
        // also make sure the commandn is not just & hence adding the condition of i > 0
        if (strcmp(args[i - 1], "&") == 0 && i > 0) {
            // change the parentprocess flag if we find & 
            parentprocess = 1;
            // set the element of & in the list to NULL
            args[i - 1] = NULL;
        }

        //fork set up
        pid_t pid;
        pid = fork();

        if (pid == 0) {
            //child process
            //run the commands in args
            execvp(args[0], args);
            //if we get here then execvp has failed
            printf("invalid command given\n");
            //exit child process
            _exit(1);

        } else {
            //parent process
            //check if background parent processing is needed
            if (parentprocess == 0) {
                //wait if no &
                wait(NULL);
            } else {
                // & is included, parent doesnt wait
            }
        }
    }

    return 0;

}
