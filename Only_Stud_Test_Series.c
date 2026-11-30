
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CORRECT_MARKS  4
#define WRONG_MARKS  (-1)

enum { PHYSICS, CHEMISTRY, MATHS, SUBJECTS };

static const char *subjectName[SUBJECTS] = {
    "Physics", "Chemistry", "Mathematics"
};

typedef struct {
    int subject;
    const char *text;
    const char *opt[4];
    int answer;
} Question;

static const Question bank[] = {
    {PHYSICS, "The SI unit of force is:",
        {"Joule", "Newton", "Watt", "Pascal"}, 2},

    {PHYSICS, "Approximate value of g on Earth's surface (m/s^2):",
        {"1.6", "9.8", "98", "0.98"}, 2},

    {PHYSICS, "Speed of light in vacuum is approximately:",
        {"3 x 10^6 m/s", "3 x 10^8 m/s",
         "3 x 10^10 m/s", "3 x 10^5 m/s"}, 2},

    {CHEMISTRY, "Atomic number of carbon is:",
        {"4", "6", "8", "12"}, 2},

    {CHEMISTRY, "pH of pure water at 25 C is:",
        {"0", "5", "7", "14"}, 3},

    {CHEMISTRY, "Chemical formula of common salt:",
        {"KCl", "NaCl", "CaCl2", "NaOH"}, 2},

    {MATHS, "d/dx (sin x) equals:",
        {"-cos x", "cos x", "-sin x", "tan x"}, 2},

    {MATHS, "Value of sin 90 degrees:",
        {"0", "1/2", "1", "-1"}, 3},

    {MATHS, "Integral of 2x dx is:",
        {"x^2 + C", "2x^2 + C", "x + C", "2 + C"}, 1},
};

#define NQ ((int)(sizeof(bank) / sizeof(bank[0])))

static int readChoice(void)
{
    char buf[100];
    char *end;
    long v;

    if (!fgets(buf, sizeof(buf), stdin))
        return -1;

    v = strtol(buf, &end, 10);

    while (*end == ' ' || *end == '\t' || *end == '\n')
        end++;

    if (end == buf || *end != '\0' || v < 0 || v > 4)
        return -1;

    return (int)v;
}

static void instructions(void)
{
    printf("\n========== INSTRUCTIONS ==========\n");
    printf("Correct answer : +4 marks\n");
    printf("Wrong answer   : -1 mark\n");
    printf("Skipped        :  0 marks\n");
    printf("Enter 1-4 to answer a question.\n");
    printf("Enter 0 to skip a question.\n");
    printf("===============================\n");
}

/* subject = -1 means full mock */
static void runTest(int subject)
{
    int score = 0;
    int correct = 0;
    int wrong = 0;
    int skipped = 0;
    int asked = 0;

    int subScore[SUBJECTS] = {0};
    int subCorrect[SUBJECTS] = {0};
    int subWrong[SUBJECTS] = {0};
    int subSkipped[SUBJECTS] = {0};

    /* Store answers for review */
    int userAnswers[NQ];
    for (int i = 0; i < NQ; i++)
        userAnswers[i] = -1;

    instructions();

    for (int i = 0; i < NQ; i++)
    {
        if (subject != -1 && bank[i].subject != subject)
            continue;

        asked++;

        printf("\n-----------------------------------\n");
        printf("Q%d [%s]\n%s\n",
               asked,
               subjectName[bank[i].subject],
               bank[i].text);

        for (int k = 0; k < 4; k++)
            printf("%d) %s\n", k + 1, bank[i].opt[k]);

        int c;

        do
        {
            printf("Your answer (0 to skip): ");
            c = readChoice();

            if (c == -1)
                printf("Invalid input! Enter 0-4 only.\n");

        } while (c == -1);

        userAnswers[i] = c;

        if (c == 0)
        {
            skipped++;
            subSkipped[bank[i].subject]++;
        }
        else if (c == bank[i].answer)
        {
            correct++;
            score += CORRECT_MARKS;

            subCorrect[bank[i].subject]++;
            subScore[bank[i].subject] += CORRECT_MARKS;
        }
        else
        {
            wrong++;
            score += WRONG_MARKS;

            subWrong[bank[i].subject]++;
            subScore[bank[i].subject] += WRONG_MARKS;
        }
    }

    /* ================= RESULTS ================= */

    int maximumMarks = asked * CORRECT_MARKS;
    double percentage = 0.0;
    double accuracy = 0.0;

    if (maximumMarks > 0)
        percentage = ((double)score / maximumMarks) * 100.0;

    if (correct + wrong > 0)
        accuracy = ((double)correct / (correct + wrong)) * 100.0;

    printf("\n\n====================================\n");
    printf("           ONLY STUD RESULT\n");
    printf("====================================\n");

    printf("Questions       : %d\n", asked);
    printf("Correct        : %d\n", correct);
    printf("Wrong          : %d\n", wrong);
    printf("Skipped        : %d\n", skipped);

    printf("------------------------------------\n");
    printf("Total Score    : %d / %d\n", score, maximumMarks);
    printf("Percentage     : %.2f%%\n", percentage);
    printf("Accuracy       : %.2f%%\n", accuracy);
    printf("------------------------------------\n");

    /* Subject-wise performance */
    printf("       SUBJECT-WISE ANALYSIS\n");
    printf("------------------------------------\n");

    for (int s = 0; s < SUBJECTS; s++)
    {
        if (subject != -1 && s != subject)
            continue;

        printf("%s\n", subjectName[s]);
        printf("  Correct : %d\n", subCorrect[s]);
        printf("  Wrong   : %d\n", subWrong[s]);
        printf("  Skipped : %d\n", subSkipped[s]);
        printf("  Score   : %d\n", subScore[s]);
        printf("------------------------------------\n");
    }

    /* ================= ANSWER REVIEW ================= */

    printf("\n\n========== ANSWER REVIEW ==========\n");

    int qNo = 0;

    for (int i = 0; i < NQ; i++)
    {
        if (subject != -1 && bank[i].subject != subject)
            continue;

        qNo++;

        printf("\nQ%d [%s]\n", qNo, subjectName[bank[i].subject]);
        printf("%s\n", bank[i].text);

        int c = userAnswers[i];

        if (c == 0)
        {
            printf("Your answer   : Skipped\n");
        }
        else if (c >= 1 && c <= 4)
        {
            printf("Your answer   : %d) %s\n",
                   c, bank[i].opt[c - 1]);
        }

        printf("Correct answer: %d) %s\n",
               bank[i].answer,
               bank[i].opt[bank[i].answer - 1]);

        if (c == bank[i].answer)
            printf("Status        : CORRECT\n");
        else if (c == 0)
            printf("Status        : SKIPPED\n");
        else
            printf("Status        : WRONG\n");

        printf("------------------------------------\n");
    }

    printf("\n       TEST COMPLETED!\n");
    printf("====================================\n");
}

int main(void)
{
    for (;;)
    {
        printf("\n====================================\n");
        printf("    ONLY STUD - JEE MAINS SERIES\n");
        printf("====================================\n");

        printf("1. Full Mock Test\n");
        printf("2. Physics Test\n");
        printf("3. Chemistry Test\n");
        printf("4. Mathematics Test\n");
        printf("5. Instructions\n");
        printf("6. Exit\n");

        printf("------------------------------------\n");
        printf("Choose an option: ");

        char buf[100];
        if (!fgets(buf, sizeof(buf), stdin))
            break;

        int choice = atoi(buf);

        switch (choice)
        {
            case 1:
                runTest(-1);
                break;

            case 2:
                runTest(PHYSICS);
                break;

            case 3:
                runTest(CHEMISTRY);
                break;

            case 4:
                runTest(MATHS);
                break;

            case 5:
                instructions();
                break;

            case 6:
                printf("\nGood luck from Only Stud!\n");
                printf("Keep practicing. Keep improving.\n");
                return 0;

            default:
                printf("Invalid choice! Please select 1-6.\n");
        }
    }

    return 0;
}
