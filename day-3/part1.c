
#include <stdio.h>
#include <stdlib.h>

int main(){

    int sum = 0;

    char line[256];

    printf("starting...\n");

    printf("opening file...\n");
    FILE *input = fopen("./data/test.txt", "r");

    int linenum = 1;

    if (input != NULL){
        while (fgets(line, sizeof(line), input)) {
            
            printf("Line %d: %s\n", linenum, line);
            
            int first_highest = -1;
            int next_highest = -1;
            int joltage;

            int index = 0;

            // inspect each digit in line
            for (char *p = line; *p != '\0' && *p != '\n'; p++) {

                int digit = *p - '0';

                // if either assignments are empty assign, assign the digit (starting with first_highest)
                if (first_highest == -1) {
                    first_highest = digit;
                    continue;
                }
                if (next_highest == -1) {
                    next_highest = digit;
                    continue;
                }

                // if digit is higher than first_highest and not last digit in line
                if (digit > first_highest && *(p+1) != '\n' && *(p+1) != '\0') {
                    first_highest = digit;
                    next_highest = -1;
                    continue;
                }
                // if digit is higher than next_highest replace it 
                if (digit > next_highest) {
                    next_highest = digit;
                    continue;
                }

            }

            joltage = first_highest * 10 + next_highest;

            //printf("First highest: %d\n", first_highest);
            //printf("Next highest: %d\n", next_highest);

            printf("Joltage: %d\n", joltage);
            
            sum += joltage;

            printf("Running Total: %d\n\n\n", sum);

            linenum++;
        }
    }
    printf("Total Joltage: %d.\n", sum);

    printf("closing file & finishing up \n");

    fclose(input);

    return 0;
}