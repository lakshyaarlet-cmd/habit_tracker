#include <stdio.h>
#include <string.h>

struct Habit {
    char name[30];
    int status;   // 1 = done, 0 = not done
};

int main() {
    struct Habit h[4] = {
        {"Study", 0},
        {"Exercise", 0},
        {"Reading", 0},
        {"Drink Water", 0}
    };

    int choice, i, doneCount = 0;
    FILE *fp;

    while (1) {
        printf("\n--- DAILY HABIT TRACKER ---\n");
        printf("1. Mark Today's Habits\n");
        printf("2. View Today's Progress\n");
        printf("3. Save Today's Record\n");
        printf("4. View Saved Records\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            for (i = 0; i < 4; i++) {
                printf("Did you complete %s? (1-Yes / 0-No): ", h[i].name);
                scanf("%d", &h[i].status);
            }
            printf("Habits updated successfully!\n");
            break;

        case 2:
            doneCount = 0;
            for (i = 0; i < 4; i++) {
                if (h[i].status == 1)
                    doneCount++;
            }
            printf("You completed %d out of 4 habits.\n", doneCount);
            printf("Today's Progress: %.2f%%\n", (doneCount / 4.0) * 100);
            break;

        case 3:
            fp = fopen("habit_record.txt", "a");
            if (fp == NULL) {
                printf("File error!\n");
                break;
            }
            fprintf(fp, "Daily Habit Record:\n");
            for (i = 0; i < 4; i++) {
                fprintf(fp, "%s : %s\n", h[i].name,
                        h[i].status ? "Done" : "Not Done");
            }
            fprintf(fp, "----------------------\n");
            fclose(fp);
            printf("Record saved successfully!\n");
            break;

        case 4:
            fp = fopen("habit_record.txt", "r");
            if (fp == NULL) {
                printf("No records found!\n");
                break;
            }
            char ch;
            while ((ch = fgetc(fp)) != EOF) {
                printf("%c", ch);
            }
            fclose(fp);
            break;

        case 5:
            printf("Thank you for using Daily Habit Tracker!\n");
            return 0;

        default:
            printf("Invalid choice! Try again.\n");
        }
    }
}
