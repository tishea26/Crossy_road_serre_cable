/**
 * assertion.c
 *
 * Defines the assertion pretty-printer used in the tests
 */

#define NEIGHBORS 4
#define LINE_LENGTH 60

#include <stdio.h>  /* printf */
#include <stdlib.h> /* exit */
#include <strings.h>

int __libc_assertion__power_of_10(int number) {
    int result = 0;
    while (number >= 10) {
        number /= 10;
        result++;
    }
    return result;
}

void test(int result, const char caller[], char file[], int line_number) {
    // if the test returned a bad result
    if (!result) {
        // tell the end-user that there is a problem on the defined line.
        printf("❌ \033[1;1m%s:%d\033[0m: test \033[95mfailure\033[0m from "
               "function \033[1;1m%s\033[0m\n",
               file, line_number, caller);

        // trying to show to the end-user what the test definition looks like
        FILE *buffer = fopen(file, "r");
        if (buffer) {
            printf("Preview of file \033[1;1m%s\033[0m around "
                   "\033[1;1mL%d\033[0m\n",
                   strrchr(file, '/') + 1, line_number);

            const int max_number = line_number + NEIGHBORS;
            const int max_number_power =
                __libc_assertion__power_of_10(max_number);

            // ceiling of the frame
            printf("╔");
            for (size_t i = 0; i < LINE_LENGTH + 7 + max_number_power; i++)
                printf("═");
            printf("╗\n");

            char c; // this will hold every character of the input file
            // int line_counter;

            // NEIGHBORS is the number of padding lines, extra lines before and
            // after the line we need to show
            for (size_t i = 0; i < max_number; i++) {
                // this will hold the current character index
                int  current_char = 0;
                char current_line[LINE_LENGTH + 1];
                for (size_t i = 0; i < LINE_LENGTH; i++)
                    current_line[i] = ' ';

                while ((c = getc(buffer)) !=
                       '\n') // while we are in the same line
                {
                    if (c == EOF) // if we are at the end of the file
                        break;
                    if (current_char < LINE_LENGTH) {
                        current_line[current_char] = c;
                        current_char++;
                    }
                }
                current_line[LINE_LENGTH] = '\0';
                // printf("%d -> %s\n", i + 1, current_line);
                if (i >= (line_number - NEIGHBORS - 1)) {
                    const int current_power =
                        __libc_assertion__power_of_10(i + 1);
                    const int padding_length = max_number_power - current_power;
                    char     *padding        = malloc(padding_length + 1);
                    memset(padding, ' ', padding_length);
                    padding[padding_length + 1] = '\0';
                    printf("║%sL%lu%s %s\033[0m ║\n",
                           (i == line_number - 1) ? "\033[91m > "
                                                  : "\033[90m   ",
                           i + 1, padding, current_line);
                    free(padding);
                }
                if (c == EOF)
                    break;
            }
            fclose(buffer);

            // floor of the frame
            printf("╚");
            for (size_t i = 0; i < LINE_LENGTH + 7 + max_number_power; i++)
                printf("═");
            printf("╝\n");
        }
        // emulating a raised error
        // exiting anyways, because the test failed
        exit(1);
    }
    // if the test was successful
    printf("✅ \033[1;1m%s:%d\033[0m: test \033[92msuccess\033[0m from "
           "function \033[1;1m%s\033[0m\n",
           file, line_number, caller);
    return;
}

void assertion(int result, char *error, char *msg, const char *caller,
               char file[], int line_number) {
    // if the test returned a bad result
    if (!result) {
        const char *filename = strrchr(file, '/') + 1;

        // tell the end-user that there is a problem on the defined line.
        printf("An error occured at runtime in function \033[1;96m%s\033[0m "
               "defined in \033[1;96m%s\033[0m\n\n",
               caller, filename);
        printf("\033[95m×\033[0m File \033[1;1m%s:%d\033[0m\n", file,
               line_number);
        printf("\033[95m├─>\033[0m \033[91m%s\033[0m \033[90m(on line "
               "%d)\033[0m\n",
               caller, line_number);
        printf("\033[95m╰─>\033[0m \033[1;91m%s\033[0m %s\n\n", error, msg);

        // trying to show to the end-user what the test definition looks like
        FILE *buffer = fopen(file, "r");
        if (buffer) {
            printf("Preview of file \033[1;1m%s\033[0m around "
                   "\033[1;1mL%d\033[0m\n",
                   filename, line_number);

            const int max_number = line_number + NEIGHBORS;
            const int max_number_power =
                __libc_assertion__power_of_10(max_number);

            // ceiling of the frame
            printf("╔");
            for (size_t i = 0; i < LINE_LENGTH + 7 + max_number_power; i++)
                printf("═");
            printf("╗\n");

            char c; // this will hold every character of the input file
            // int line_counter;

            // NEIGHBORS is the number of padding lines, extra lines before and
            // after the line we need to show
            for (size_t i = 0; i < max_number; i++) {
                // this will hold the current character index
                int  current_char = 0;
                char current_line[LINE_LENGTH + 1];
                for (size_t i = 0; i < LINE_LENGTH; i++)
                    current_line[i] = ' ';

                while ((c = getc(buffer)) !=
                       '\n') // while we are in the same line
                {
                    if (c == EOF) // if we are at the end of the file
                        break;
                    if (current_char < LINE_LENGTH) {
                        current_line[current_char] = c;
                        current_char++;
                    }
                }
                current_line[LINE_LENGTH] = '\0';
                // printf("%d -> %s\n", i + 1, current_line);
                if (i >= (line_number - NEIGHBORS - 1)) {
                    const int current_power =
                        __libc_assertion__power_of_10(i + 1);
                    const int padding_length = max_number_power - current_power;
                    char     *padding        = malloc(padding_length + 1);
                    memset(padding, ' ', padding_length);
                    padding[padding_length + 1] = '\0';
                    printf("║%sL%lu%s %s\033[0m ║\n",
                           (i == line_number - 1) ? "\033[91m > "
                                                  : "\033[90m   ",
                           i + 1, padding, current_line);
                    free(padding);
                }
                if (c == EOF)
                    break;
            }
            fclose(buffer);

            // floor of the frame
            printf("╚");
            for (size_t i = 0; i < LINE_LENGTH + 7 + max_number_power; i++)
                printf("═");
            printf("╝\n");
        }
        // emulating a raised error
        // exiting anyways, because the test failed
        exit(1);
    }
    // if the test was successful
    return;
}