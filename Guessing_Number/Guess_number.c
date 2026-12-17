#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(){
    int random, guess, attempts = 0;
    srand(time(NULL));
    printf("Welcome to the Guess the Number Game!\n");
    random = rand() % 100 + 1; // Generate a random number between 1 and 100

    do{
        printf("Enter your guess (1-100): ");
        scanf("%d", &guess);
        attempts++;

        if(guess < random){
            printf("Too low! Try again.\n");
        } else if(guess > random){
            printf("Too high! Try again.\n");
        } else {
            printf("Congratulations! You've guessed the number %d in %d attempts.\n", random, attempts);
        }
    } while(guess != random);

    printf("Thank you for playing!\n");
    printf("developed by: Gracy kolluri");

    return 0;
}
