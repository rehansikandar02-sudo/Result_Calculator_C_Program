#include <stdio.h>

int main()
{
    char name[50], roll_number[30];
    char subject_name[20][40];

    float total_marks[20];
    float obtained_marks[20];

    float total_sum, obtained_sum, percentage;

    int total_subjects, choice, i;
    int edit_choice, confirm, subject_no;

    do
    {
        printf("\n===== STUDENT RESULT =====\n");

        printf("Enter student name: ");
        scanf(" %49[^\n]", name);

        printf("Enter roll number: ");
        scanf(" %29[^\n]", roll_number);

        do
        {
            printf("Enter total subjects (1-20): ");
            scanf("%d", &total_subjects);

            if (total_subjects < 1 || total_subjects > 20)
                printf("Invalid number! Try again.\n");

        } while (total_subjects < 1 || total_subjects > 20);

        for (i = 0; i < total_subjects; i++)
        {
            printf("\nSubject %d\n", i + 1);

            printf("Enter subject name: ");
            scanf(" %39[^\n]", subject_name[i]);

            do
            {
                printf("Enter total marks: ");
                scanf("%f", &total_marks[i]);

                if (total_marks[i] < 1 || total_marks[i] > 1000)
                    printf("Invalid marks! Try again.\n");

            } while (total_marks[i] < 1 || total_marks[i] > 1000);

            do
            {
                printf("Enter obtained marks: ");
                scanf("%f", &obtained_marks[i]);

                if (obtained_marks[i] < 0 || obtained_marks[i] > total_marks[i])
                    printf("Invalid marks! Try again.\n");

            } while (obtained_marks[i] < 0 || obtained_marks[i] > total_marks[i]);
        }

        // Review and Edit Section
        do
        {
            printf("\n===== REVIEW DETAILS =====\n");

            printf("Name: %s\n", name);
            printf("Roll Number: %s\n", roll_number);

            for (i = 0; i < total_subjects; i++)
            {
                printf("\n%d. %s\n", i + 1, subject_name[i]);
                printf("Total Marks: %.2f\n", total_marks[i]);
                printf("Obtained Marks: %.2f\n", obtained_marks[i]);
            }

            printf("\n1. Confirm details");
            printf("\n2. Edit details");
            printf("\nEnter choice: ");
            scanf("%d", &confirm);

            if (confirm == 2)
            {
                printf("\n===== EDIT MENU =====\n");
                printf("1. Edit student name\n");
                printf("2. Edit roll number\n");
                printf("3. Edit subject details\n");
                printf("4. Back to review\n");

                printf("Enter choice: ");
                scanf("%d", &edit_choice);

                if (edit_choice == 1)
                {
                    printf("Enter new name: ");
                    scanf(" %49[^\n]", name);
                }
                else if (edit_choice == 2)
                {
                    printf("Enter new roll number: ");
                    scanf(" %29[^\n]", roll_number);
                }
                else if (edit_choice == 3)
                {
                    printf("Enter subject number (1-%d): ", total_subjects);
                    scanf("%d", &subject_no);

                    if (subject_no >= 1 && subject_no <= total_subjects)
                    {
                        i = subject_no - 1;

                        printf("New subject name: ");
                        scanf(" %39[^\n]", subject_name[i]);

                        do
                        {
                            printf("New total marks: ");
                            scanf("%f", &total_marks[i]);

                            if (total_marks[i] < 1 || total_marks[i] > 1000)
                                printf("Invalid marks!\n");

                        } while (total_marks[i] < 1 || total_marks[i] > 1000);

                        do
                        {
                            printf("New obtained marks: ");
                            scanf("%f", &obtained_marks[i]);

                            if (obtained_marks[i] < 0 || obtained_marks[i] > total_marks[i])
                                printf("Invalid marks!\n");

                        } while (obtained_marks[i] < 0 || obtained_marks[i] > total_marks[i]);
                    }
                    else
                    {
                        printf("Invalid subject number!\n");
                    }
                }
            }

        } while (confirm != 1);

        // Calculate Result
        total_sum = 0;
        obtained_sum = 0;

        for (i = 0; i < total_subjects; i++)
        {
            total_sum += total_marks[i];
            obtained_sum += obtained_marks[i];
        }

        percentage = (obtained_sum / total_sum) * 100;

        printf("\n========== FINAL RESULT ==========\n");

        printf("Name: %s\n", name);
        printf("Roll Number: %s\n", roll_number);

        for (i = 0; i < total_subjects; i++)
        {
            printf("%s: %.2f / %.2f\n",
                   subject_name[i],
                   obtained_marks[i],
                   total_marks[i]);
        }

        printf("\nTotal Marks: %.2f\n", total_sum);
        printf("Obtained Marks: %.2f\n", obtained_sum);
        printf("Percentage: %.2f%%\n", percentage);

        if (percentage >= 80)
            printf("Grade: A+\n");
        else if (percentage >= 70)
            printf("Grade: A\n");
        else if (percentage >= 60)
            printf("Grade: B\n");
        else if (percentage >= 50)
            printf("Grade: C\n");
        else if (percentage >= 40)
            printf("Grade: D\n");
        else if (percentage >= 33)
            printf("Grade: E\n");
        else
            printf("Grade: F (Fail)\n");

        printf("\n1. Calculate another result");
        printf("\n2. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

    } while (choice == 1);

    printf("\nProgram ended. Thank you!\n");

    return 0;
}
