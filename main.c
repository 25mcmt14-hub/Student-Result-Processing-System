#include <stdio.h>
#include <string.h>

#define MAX 50
#define SUBJECTS 7

struct Student {
    char id[20];
    char name[100];
    int marks[SUBJECTS];
    int total;
    float percentage;
    char grade[3];
    float cgpa;
};

void calculateResult(struct Student *s) {
    s->total = 0;
    for (int i = 0; i < SUBJECTS; i++) {
        s->total += s->marks[i];
    }

    s->percentage = (s->total / (SUBJECTS * 100.0)) * 100;

    if (s->percentage >= 90)
        strcpy(s->grade, "O");
    else if (s->percentage >= 85)
        strcpy(s->grade, "A+");
    else if (s->percentage >= 75)
        strcpy(s->grade, "A");
    else if (s->percentage >= 65)
        strcpy(s->grade, "B+");
    else if (s->percentage >= 60)
        strcpy(s->grade, "B");
    else if (s->percentage >= 55)
        strcpy(s->grade, "C");
    else if (s->percentage >= 50)
        strcpy(s->grade, "D");
    else
        strcpy(s->grade, "F");

    s->cgpa = s->percentage / 10;
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open input file\n");
        return 1;
    }

    struct Student s[MAX];
    int n;

    fscanf(fp, "%d\n", &n);

    for (int i = 0; i < n; i++) {
        fgets(s[i].id, sizeof(s[i].id), fp);
        s[i].id[strcspn(s[i].id, "\n")] = '\0';

        fgets(s[i].name, sizeof(s[i].name), fp);
        s[i].name[strcspn(s[i].name, "\n")] = '\0';

        for (int j = 0; j < SUBJECTS; j++) {
            fscanf(fp, "%d", &s[i].marks[j]);
        }
        fgetc(fp); // consume newline

        calculateResult(&s[i]);
    }

    fclose(fp);

    float classAvg = 0, highest, lowest;
    highest = lowest = s[0].percentage;

    int gradeCount[8] = {0}; // O, A+, A, B+, B, C, D, F

    printf("\nID     NAME                         TOTAL   %%      GRADE   CGPA\n");
    printf("------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-6s %-28s %-7d %-6.2f %-7s %.2f\n",
               s[i].id, s[i].name, s[i].total,
               s[i].percentage, s[i].grade, s[i].cgpa);

        classAvg += s[i].percentage;

        if (s[i].percentage > highest) highest = s[i].percentage;
        if (s[i].percentage < lowest) lowest = s[i].percentage;

        if (strcmp(s[i].grade, "O") == 0) gradeCount[0]++;
        else if (strcmp(s[i].grade, "A+") == 0) gradeCount[1]++;
        else if (strcmp(s[i].grade, "A") == 0) gradeCount[2]++;
        else if (strcmp(s[i].grade, "B+") == 0) gradeCount[3]++;
        else if (strcmp(s[i].grade, "B") == 0) gradeCount[4]++;
        else if (strcmp(s[i].grade, "C") == 0) gradeCount[5]++;
        else if (strcmp(s[i].grade, "D") == 0) gradeCount[6]++;
        else gradeCount[7]++;
    }

    printf("\nClass Average Percentage: %.2f\n", classAvg / n);
    printf("Highest Percentage: %.2f\n", highest);
    printf("Lowest Percentage: %.2f\n", lowest);

    printf("\nGrade Distribution:\n");
    printf("O  : %d\n", gradeCount[0]);
    printf("A+ : %d\n", gradeCount[1]);
    printf("A  : %d\n", gradeCount[2]);
    printf("B+ : %d\n", gradeCount[3]);
    printf("B  : %d\n", gradeCount[4]);
    printf("C  : %d\n", gradeCount[5]);
    printf("D  : %d\n", gradeCount[6]);
    printf("F  : %d\n", gradeCount[7]);

    return 0;
}

