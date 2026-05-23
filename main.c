#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char question[101];
    char answers[4][51];
    char correctAnswer;
    char rewardLevel;      
    char reward[14];
} Turn;

#define TOTALROUNDS 15

void setRewardLevel(Turn turn[], int turnIndex) {
    turn[turnIndex].rewardLevel = '+';
}

void showRewardLevel(Turn turn[]) {
    
    printf("\n+-----------------+\n");
    for (int i = TOTALROUNDS - 1; i >= 0; i--) {
        printf("| %c %-13s |\n", turn[i].rewardLevel, turn[i].reward);
        
        if (i == TOTALROUNDS -1 || 
            i == TOTALROUNDS - 5 || 
            i == TOTALROUNDS - 6 || 
            i == TOTALROUNDS - 10|| 
            i == TOTALROUNDS - 11 || 
            i == TOTALROUNDS - 14) {
            printf("+-----------------+\n");
        }
        
    }
    printf("|-----------------|\n");
}

void showLevel(Turn turn[], int turnIndex){
    printf("\n%s (Choose x to leave)\n", turn[turnIndex].question);
    
    for (int i = 0; i < 4; i++) {
        printf(" %c) %s\n", 'A' + i, turn[turnIndex].answers[i]);
    }
}

int isGuessCorrect(Turn turn[], int turnIndex, char guess) {
    return turn[turnIndex].correctAnswer == guess;
}

int main() {
    
Turn turns[TOTALROUNDS] = {
    { "Which animal barks?", { "Cat", "Cow", "Dog", "Horse" }, 'C', ' ', "10 000 Ft" },
    { "How many days are in a week?", { "5", "6", "7", "8" }, 'C', ' ', "20 000 Ft" },
    { "Which color is not in HU flag?", { "Red", "White", "Green", "Blue" }, 'D', ' ', "50 000 Ft" },
    { "Closest planet to the Sun?", { "Earth", "Venus", "Mercury", "Mars" }, 'C', ' ', "100 000 Ft" },
    { "Which month has 28 days?", { "February", "January", "All months", "None" }, 'C', ' ', "250 000 Ft" },

    { "Who wrote Toldi?", { "Petofi Sandor", "Arany Janos", "Jokai Mor", "Mikszath Kalman" }, 'B', ' ', "500 000 Ft" },
    { "Which river flows through Budapest?", { "Tisza", "Drava", "Danube", "Sava" }, 'C', ' ', "750 000 Ft" },
    { "How many degrees is a right angle?", { "45", "60", "90", "180" }, 'C', ' ', "1 000 000 Ft" },
    { "Capital of Australia?", { "Sydney", "Canberra", "Melbourne", "Perth" }, 'B', ' ', "1 500 000 Ft" },
    { "What does WWW stand for?", { "World Wide Web", "Web World Wide", "Wide World Web", "Web Web Web" }, 'A', ' ', "2 000 000 Ft" },

    { "Most common gas in atmosphere?", { "Oxygen", "Carbon dioxide", "Nitrogen", "Hydrogen" }, 'C', ' ', "5 000 000 Ft" },
    { "Year of the Battle of Mohacs?", { "1456", "1526", "1686", "1848" }, 'B', ' ', "10 000 000 Ft" },
    { "First king of Hungary?", { "Geza", "Laszlo", "Stephen I", "Koppany" }, 'C', ' ', "15 000 000 Ft" },
    { "Chemical symbol of gold?", { "Ag", "Au", "Fe", "Cu" }, 'B', ' ', "25 000 000 Ft" },
    { "Hungarian language family?", { "Slavic", "Germanic", "Romance", "Finno-Ugric" }, 'D', ' ', "50 000 000 Ft" }
};

    char guess = ' ';
    int turnIndex = 0;
    char fixPrice[14];
    while (guess == ' ') {

        setRewardLevel(turns, turnIndex - 1);
        showRewardLevel(turns);
        showLevel(turns, turnIndex);

        printf("My guess is: ");
        scanf(" %c", &guess);
        guess = toupper(guess);
        
        if(guess == 'X'){
            if (turnIndex > 0) {
                printf("\nThe correct anser is %c\n", turns[turnIndex].correctAnswer);
                printf("You have won %s\n", fixPrice);
                break;
            }else{
                printf("You have won 0 Ft\n");
                break;
            }
        }

        if (guess < 'A' || guess > 'D') {
            printf("\nPlease choose between A and D\n");
            guess = ' ';
            continue;
        }
      
        if(isGuessCorrect(turns, turnIndex, guess)) {
            printf("\nCorrect!\n");
            if (turnIndex == 0 || turnIndex == 4 || turnIndex == 9) {
                strcpy(fixPrice, turns[turnIndex].reward);
                printf("Your fixed price is %s\n", fixPrice);
            }else if(turnIndex == 14) {
                printf("\nYou became a millionaire!");
                printf("\nYou won %s!\n", turns[14].reward);
                break;
            }
        }else {
            printf("\nThe correct anser is %c\n", turns[turnIndex].correctAnswer);
            if (turnIndex > 0) {
                printf("You have won %s\n", fixPrice);
                break;
            }else{
                printf("You have won 0 Ft\n");
                break;
            }
        }

        turnIndex++;
        guess = ' ';
    }

    return 0;
}