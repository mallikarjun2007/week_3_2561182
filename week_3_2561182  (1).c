#include <stdio.h>
#include <string.h>

struct Student {
    int rollNo;
    char name[50];
    float marks[5];
    float total;
    float average;
};

void main() {
    struct Student s[10], temp;
    char subjects[5][20] = {"Math", "Science", "English", "History", "CS"};
    float highestMarks[5] = {0, 0, 0, 0, 0};
    char topperNames[5][50];

    // 1. Input Data
    for (int i = 0; i < 10; i++) {
        printf("\nEnter details for Student %d:\n", i + 1);
        printf("Roll No: ");
        scanf("%d", &s[i].rollNo);
        printf("Name: ");
        scanf("%s", s[i].name);
        
        s[i].total = 0;
        for (int j = 0; j < 5; j++) {
            printf("Enter marks for %s: ", subjects[j]);
            scanf("%f", &s[i].marks[j]);
            s[i].total += s[i].marks[j];
            
            // Check for Subject Topper
            if (s[i].marks[j] > highestMarks[j]) {
                highestMarks[j] = s[i].marks[j];
                strcpy(topperNames[j], s[i].name);
            }
        }
        s[i].average = s[i].total / 5.0;
    }

    // 2. Display Result Table
    printf("\n--- Student Result System ---\n");
    printf("%-10s %-15s %-8s %-8s %-8s %-8s %-8s %-10s %-8s\n", 
           "Roll No", "Name", "Sub1", "Sub2", "Sub3", "Sub4", "Sub5", "Total", "Avg");
    for (int i = 0; i < 10; i++) {
        printf("%-10d %-15s", s[i].rollNo, s[i].name);
        for (int j = 0; j < 5; j++) {
            printf("%-8.2f ", s[i].marks[j]);
        }
        printf("%-10.2f %-8.2f\n", s[i].total, s[i].average);
    }

    // 3. Find Top 3 Ranks (Bubble Sort by Average)
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9 - i; j++) {
            if (s[j].average < s[j + 1].average) {
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    printf("\n--- Top 3 Rank Students ---\n");
    for (int i = 0; i < 3; i++) {
        printf("Rank %d: %s - Average: %.2f\n", i + 1, s[i].name, s[i].average);
    }

    // 4. Display Subject-wise Toppers
    printf("\n--- Subject-wise Highest Marks ---\n");
    for (int j = 0; j < 5; j++) {
        printf("%-10s: %.2f (By %s)\n", subjects[j], highestMarks[j], topperNames[j]);
    }
}
    