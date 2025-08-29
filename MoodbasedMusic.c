#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOODS 5
#define MAX_LENGTH 30

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void suggestMusic(char *mood) {
    if (strcmp(mood, "happy") == 0) {
        printf("- Upbeat pop and dance music\n");
    } else if (strcmp(mood, "sad") == 0) {
        printf("- Mellow acoustic and blues\n");
    } else if (strcmp(mood, "relaxed") == 0) {
        printf("- Ambient, jazz, and chill-out\n");
    } else if (strcmp(mood, "energetic") == 0) {
        printf("- Rock and hip-hop\n");
    } else if (strcmp(mood, "romantic") == 0) {
        printf("- Soft R&B and love ballads\n");
    } else {
        printf("- Explore diverse genres today!\n");
    }
}

int splitMoods(char *input, char moods[][MAX_LENGTH]) {
    int count = 0;
    char *token = strtok(input, ",");
    while (token != NULL && count < MAX_MOODS) {
        while(*token == ' ') token++;
        toLowerCase(token);
        strncpy(moods[count], token, MAX_LENGTH - 1);
        moods[count][MAX_LENGTH - 1] = '\0';
        count++;
        token = strtok(NULL, ",");
    }
    return count;
}

int main() {
    char input[100];
    char moods[MAX_MOODS][MAX_LENGTH];
    int moodCount;
    char choice;

    printf("Welcome to Mood-Based Music Recommender!\n");

    do {
        printf("\nEnter your current mood(s) (e.g. happy, sad, relaxed). You can enter up to %d moods separated by commas:\n> ", MAX_MOODS);
        fgets(input, sizeof(input), stdin);

        input[strcspn(input, "\n")] = 0;

        moodCount = splitMoods(input, moods);

        printf("\nBased on your mood(s), we suggest you listen to:\n");
        for (int i = 0; i < moodCount; i++) {
            printf("For mood '%s':\n", moods[i]);
            suggestMusic(moods[i]);
        }

        printf("\nWould you like to enter moods again? (y/n): ");
        scanf(" %c", &choice);

        while (getchar() != '\n');

    } while (choice == 'y' || choice == 'Y');

    printf("\nThank you for using the Mood-Based Music Recommender. Enjoy your music!\n");
    return 0;
}
