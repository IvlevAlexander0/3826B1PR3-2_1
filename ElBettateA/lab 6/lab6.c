
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>
#include <locale.h>

typedef double (*NextTermFunction)(double, double, int);
typedef double (*ReferenceFunction)(double);


double nextSinTerm(double term, double x, int k)
{
    return -term * x * x / ((2.0 * k + 2) * (2.0 * k + 3));
}

double nextCosTerm(double term, double x, int k)
{
    return -term * x * x / ((2.0 * k + 1) * (2.0 * k + 2));
}

double nextExpTerm(double term, double x, int k)
{
    return term * x / (k + 1);
}


double calculateSeries(
    double x,
    int terms,
    double firstTerm,
    NextTermFunction nextTerm)
{
    double sum = firstTerm;
    double term = firstTerm;

    for (int k = 0; k < terms - 1; k++)
    {
        term = nextTerm(term, x, k);
        sum += term;
    }

    return sum;
}


int selectFunction(
    NextTermFunction* nextTerm,
    ReferenceFunction* reference,
    double* firstTerm,
    int* functionChoice)
{
    int choice;

    printf("\nChoose a function:\n");
    printf("1. sin(x)\n");
    printf("2. cos(x)\n");
    printf("3. exp(x)\n");
    printf("Your choice: ");

    if (scanf("%d", &choice) != 1)
        return 0;

    *functionChoice = choice;

    switch (choice)
    {
    case 1:
        *nextTerm = nextSinTerm;
        *reference = sin;
        *firstTerm = 0.0;
        return 1;

    case 2:
        *nextTerm = nextCosTerm;
        *reference = cos;
        *firstTerm = 1.0;
        return 1;

    case 3:
        *nextTerm = nextExpTerm;
        *reference = exp;
        *firstTerm = 1.0;
        return 1;

    default:
        printf("Invalid function choice.\n");
        return 0;
    }
}


int readDouble(const char* message, double* value)
{
    printf("%s", message);

    if (scanf("%lf", value) != 1)
    {
        printf("Invalid input.\n");
        return 0;
    }

    return 1;
}



void singleCalculation(
    NextTermFunction nextTerm,
    ReferenceFunction reference,
    double firstTerm,
    int functionChoice)
{
    double x, epsilon;
    int maxTerms;

    if (!readDouble("Enter x: ", &x))
        return;

    if (!readDouble("Enter precision (epsilon >= 0.000001): ", &epsilon))
        return;

    if (epsilon < 0.000001)
    {
        printf("Precision must be at least 0.000001.\n");
        return;
    }

    printf("Enter maximum number of terms (1-1000): ");

    if (scanf("%d", &maxTerms) != 1 ||
        maxTerms < 1 || maxTerms > 1000)
    {
        printf("Invalid number of terms.\n");
        return;
    }

    
    if (functionChoice == 1)
        firstTerm = x;

    double referenceValue = reference(x);
    double sum = firstTerm;
    double term = firstTerm;
    int count = 1;

    for (int k = 0; k < maxTerms - 1; k++)
    {
        double next = nextTerm(term, x, k);

        if (fabs(next) < epsilon)
            break;

        term = next;
        sum += term;
        count++;
    }

    printf("\n--- Single Calculation Results ---\n");
    printf("Reference value: %.12lf\n", referenceValue);
    printf("Calculated value: %.12lf\n", sum);
    printf("Difference: %.12lf\n", fabs(referenceValue - sum));
    printf("Number of terms: %d\n", count);
}



void serialExperiment(
    NextTermFunction nextTerm,
    ReferenceFunction reference,
    double firstTerm,
    int functionChoice)
{
    double x;
    int nMax;

    if (!readDouble("Enter x: ", &x))
        return;

    printf("Enter number of experiments (1-25): ");

    if (scanf("%d", &nMax) != 1 ||
        nMax < 1 || nMax > 25)
    {
        printf("Invalid number of experiments.\n");
        return;
    }

    if (functionChoice == 1)
        firstTerm = x;

    double referenceValue = reference(x);

    printf("\nReference value: %.12lf\n", referenceValue);

    printf("\n");
    printf("%-15s %-22s %-22s\n",
        "Terms", "Calculated value", "Difference");

    printf("----------------------------------------------------------\n");

    for (int n = 1; n <= nMax; n++)
    {
        double result = calculateSeries(
            x, n, firstTerm, nextTerm);

        double difference = fabs(referenceValue - result);

        printf("%-15d %-22.12lf %-22.12lf\n",
            n, result, difference);
    }
}



int main(void)
{
    setlocale(LC_ALL, "");

    int mode;
    int functionChoice;

    NextTermFunction nextTerm = NULL;
    ReferenceFunction reference = NULL;
    double firstTerm = 0.0;

    printf("===== Taylor Series Calculator =====\n");

    printf("\nSelect mode:\n");
    printf("1. Single calculation\n");
    printf("2. Serial experiment\n");
    printf("Your choice: ");

    if (scanf("%d", &mode) != 1 ||
        (mode != 1 && mode != 2))
    {
        printf("Invalid mode.\n");
        return 1;
    }

    if (!selectFunction(
        &nextTerm,
        &reference,
        &firstTerm,
        &functionChoice))
    {
        return 1;
    }

    printf("\n");

    if (mode == 1)
    {
        singleCalculation(
            nextTerm,
            reference,
            firstTerm,
            functionChoice);
    }
    else
    {
        serialExperiment(
            nextTerm,
            reference,
            firstTerm,
            functionChoice);
    }

    return 0;
}
