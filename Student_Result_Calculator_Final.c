#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>

#define MAX_SUBJECTS 20

void read_line(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) == NULL)
        exit(0);

    if (strchr(buffer, '\n') == NULL)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
    else
    {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int valid_name(const char name[])
{
    int has_letter = 0;

    for (int i = 0; name[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)name[i];

        if (isalpha(ch))
            has_letter = 1;
        else if (name[i] != ' ')
            return 0;
    }

    return has_letter;
}

void read_name(const char *prompt, char *buffer, int size)
{
    do
    {
        printf("%s", prompt);
        read_line(buffer, size);

        if (!valid_name(buffer))
            printf("Invalid input! Use letters and spaces only.\\n");

    } while (!valid_name(buffer));
}

void read_text(const char *prompt, char *buffer, int size)
{
    do
    {
        printf("%s", prompt);
        read_line(buffer, size);

        if (buffer[0] == '\0')
            printf("Input cannot be empty! Try again.\\n");

    } while (buffer[0] == '\0');
}

double read_number(const char *prompt, double min, double max)
{
    char input[100], *end;
    double value;

    while (1)
    {
        printf("%s", prompt);
        read_line(input, sizeof(input));

        errno = 0;
        value = strtod(input, &end);

        while (isspace((unsigned char)*end))
            end++;

        if (input == end || *end != '\0' ||
            errno == ERANGE || value != value ||
            value < min || value > max)
        {
            printf("Invalid input! Enter a valid number (%.0f - %.0f).\\n",
                   min, max);
        }
        else
        {
            return value;
        }
    }
}

int read_integer(const char *prompt, int min, int max)
{
    char input[100], *end;
    long value;

    while (1)
    {
        printf("%s", prompt);
        read_line(input, sizeof(input));

        errno = 0;
        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
            end++;

        if (input == end || *end != '\0' ||
            errno == ERANGE || value < min || value > max)
        {
            printf("Invalid input! Enter a valid number (%d - %d).\\n",
                   min, max);
        }
        else
        {
            return (int)value;
        }
    }
}

void read_subject(char name[], int size,
                  double *total, double *obtained)
{
    read_name("Enter subject name: ", name, size);

    *total = read_number("Enter total marks: ", 1, 1000);

    *obtained = read_number("Enter obtained marks: ", 0, *total);
}

int main()
{
    char name[50], roll_number[30];
    char subject_name[MAX_SUBJECTS][40];

    double total_marks[MAX_SUBJECTS];
    double obtained_marks[MAX_SUBJECTS];

    double total_sum, obtained_sum, percentage;

    int total_subjects, choice, i;
    int edit_choice, confirm, subject_no;

    do
    {
        printf("\\n===== STUDENT RESULT =====\\n");

        read_name("Enter student name: ", name, sizeof(name));

        read_text("Enter roll number: ",
                  roll_number, sizeof(roll_number));

        total_subjects = read_integer(
            "Enter total subjects (1-20): ", 1, MAX_SUBJECTS);

        for (i = 0; i < total_subjects; i++)
        {
            printf("\\nSubject %d\\n", i + 1);

            read_subject(subject_name[i], sizeof(subject_name[i]),
                         &total_marks[i], &obtained_marks[i]);
        }

        // Review and edit details
        do
        {
            printf("\\n===== REVIEW DETAILS =====\\n");

            printf("Name: %s\\n", name);
            printf("Roll Number: %s\\n", roll_number);

            for (i = 0; i < total_subjects; i++)
            {
                printf("\\n%d. %s\\n", i + 1, subject_name[i]);
                printf("Total Marks: %.2f\\n", total_marks[i]);
                printf("Obtained Marks: %.2f\\n", obtained_marks[i]);
            }

            printf("\\n1. Confirm details");
            printf("\\n2. Edit details\\n");

            confirm = read_integer("Enter choice: ", 1, 2);

            if (confirm == 2)
            {
                printf("\\n===== EDIT MENU =====\\n");
                printf("1. Edit student name\\n");
                printf("2. Edit roll number\\n");
                printf("3. Edit subject details\\n");
                printf("4. Back to review\\n");

                edit_choice = read_integer("Enter choice: ", 1, 4);

                if (edit_choice == 1)
                {
                    read_name("Enter new name: ",
                              name, sizeof(name));
                }
                else if (edit_choice == 2)
                {
                    read_text("Enter new roll number: ",
                              roll_number, sizeof(roll_number));
                }
                else if (edit_choice == 3)
                {
                    subject_no = read_integer(
                        "Enter subject number: ", 1, total_subjects);

                    i = subject_no - 1;

                    printf("\\nEditing Subject %d\\n", subject_no);

                    read_subject(subject_name[i],
                                 sizeof(subject_name[i]),
                                 &total_marks[i],
                                 &obtained_marks[i]);
                }
            }

        } while (confirm != 1);

        // Calculate result
        total_sum = 0;
        obtained_sum = 0;

        for (i = 0; i < total_subjects; i++)
        {
            total_sum += total_marks[i];
            obtained_sum += obtained_marks[i];
        }

        percentage = (obtained_sum / total_sum) * 100;

        // Display final result
        printf("\\n========== FINAL RESULT ==========\\n");

        printf("Name: %s\\n", name);
        printf("Roll Number: %s\\n", roll_number);

        for (i = 0; i < total_subjects; i++)
        {
            printf("%s: %.2f / %.2f\\n",
                   subject_name[i],
                   obtained_marks[i],
                   total_marks[i]);
        }

        printf("\\nTotal Marks: %.2f\\n", total_sum);
        printf("Obtained Marks: %.2f\\n", obtained_sum);
        printf("Percentage: %.2f%%\\n", percentage);

        if (percentage >= 80)
            printf("Grade: A+\\n");
        else if (percentage >= 70)
            printf("Grade: A\\n");
        else if (percentage >= 60)
            printf("Grade: B\\n");
        else if (percentage >= 50)
            printf("Grade: C\\n");
        else if (percentage >= 40)
            printf("Grade: D\\n");
        else if (percentage >= 33)
            printf("Grade: E\\n");
        else
            printf("Grade: F (Fail)\\n");

        choice = read_integer(
            "\\n1. Calculate another result\\n2. Exit\\nEnter choice: ",
            1, 2);

    } while (choice == 1);

    printf("\\nProgram ended. Thank you!\\n");

    return 0;
}
