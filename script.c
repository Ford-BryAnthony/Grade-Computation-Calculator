#include <stdio.h>
#include <math.h>

/*
 * Grade computation for CSS (Computer Systems Servicing)
 * TLE / TVL specialization weights: Written Work 20%, Performance Tasks 60%,
 * Quarterly Assessment 20%.
 */
#define WW_WEIGHT 0.20
#define PT_WEIGHT 0.60
#define QA_WEIGHT 0.20
#define PASSING_GRADE 75
#define MAX_ITEMS 30
#define NUM_QUARTERS 4

/* Reads a number within [min, max], re-prompting on bad input */
double read_double(const char *prompt, double min, double max) {
    double value;
    char buf[100];
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof buf, stdin) && sscanf(buf, "%lf", &value) == 1
            && value >= min && value <= max)
            return value;
        printf("  Invalid input. Enter a number from %g to %g.\n", min, max);
    }
}

/* DepEd transmutation table: initial grade (0-100) -> transmuted grade (60-100) */
int transmute(double initial) {
    if (initial >= 60.0)
        return 75 + (int)floor((initial - 60.0) / 1.6 + 1e-9);
    return 60 + (int)floor(initial / 4.0 + 1e-9);
}

const char *descriptor(int grade) {
    if (grade >= 90) return "Outstanding";
    if (grade >= 85) return "Very Satisfactory";
    if (grade >= 80) return "Satisfactory";
    if (grade >= 75) return "Fairly Satisfactory";
    return "Did Not Meet Expectations";
}

/* Collects scores for one component and returns its Percentage Score (0-100) */
double component_percentage(const char *label, int min_items) {
    double total_score = 0, total_hps = 0;
    char prompt[80];
    int n, i;

    printf("\n--- %s ---\n", label);
    snprintf(prompt, sizeof prompt, "How many %s items? (%d-%d): ", label, min_items, MAX_ITEMS);
    n = (int)read_double(prompt, min_items, MAX_ITEMS);

    for (i = 0; i < n; i++) {
        double hps, score;
        snprintf(prompt, sizeof prompt, "  Item %d - highest possible score: ", i + 1);
        hps = read_double(prompt, 1, 1000);
        snprintf(prompt, sizeof prompt, "  Item %d - your score (0-%g): ", i + 1, hps);
        score = read_double(prompt, 0, hps);
        total_score += score;
        total_hps += hps;
    }

    double ps = total_score / total_hps * 100.0;
    printf("  Total: %g / %g  =  %.2f%%\n", total_score, total_hps, ps);
    return ps;
}

int main(void) {
    int quarter_grade[NUM_QUARTERS];
    int quarters, q, sum = 0;

    printf("=== CSS (Computer Systems Servicing) GRADE CALCULATOR ===\n");
    printf("Weights: Written Work 20%% | Performance Tasks 60%% | Quarterly Assessment 20%%\n");

    quarters = (int)read_double("\nHow many quarters do you want to compute? (1-4): ", 1, NUM_QUARTERS);

    for (q = 0; q < quarters; q++) {
        printf("\n==================== QUARTER %d ====================\n", q + 1);

        double ww_ps = component_percentage("Written Work", 1);
        double pt_ps = component_percentage("Performance Task", 1);
        double qa_ps = component_percentage("Quarterly Assessment", 1);

        double ww_w = ww_ps * WW_WEIGHT;
        double pt_w = pt_ps * PT_WEIGHT;
        double qa_w = qa_ps * QA_WEIGHT;
        double initial = ww_w + pt_w + qa_w;

        quarter_grade[q] = transmute(initial);
        sum += quarter_grade[q];

        printf("\n%-22s %10s %8s %10s\n", "Component", "PS (%)", "Weight", "Weighted");
        printf("---------------------------------------------------\n");
        printf("%-22s %10.2f %7.0f%% %10.2f\n", "Written Work", ww_ps, WW_WEIGHT * 100, ww_w);
        printf("%-22s %10.2f %7.0f%% %10.2f\n", "Performance Tasks", pt_ps, PT_WEIGHT * 100, pt_w);
        printf("%-22s %10.2f %7.0f%% %10.2f\n", "Quarterly Assessment", qa_ps, QA_WEIGHT * 100, qa_w);
        printf("---------------------------------------------------\n");
        printf("Initial Grade:          %.2f\n", initial);
        printf("Quarterly Grade:        %d (%s)\n", quarter_grade[q], descriptor(quarter_grade[q]));
    }

    printf("\n==================== SUMMARY ====================\n");
    for (q = 0; q < quarters; q++)
        printf("Quarter %d: %d\n", q + 1, quarter_grade[q]);

    int final_grade = (int)floor(sum / (double)quarters + 0.5);
    if (quarters == NUM_QUARTERS)
        printf("\nFINAL GRADE (CSS): %d - %s - %s\n", final_grade, descriptor(final_grade),
               final_grade >= PASSING_GRADE ? "Passed" : "Failed");
    else
        printf("\nAverage of %d quarter(s): %d - %s - %s\n", quarters, final_grade,
               descriptor(final_grade), final_grade >= PASSING_GRADE ? "Passing" : "Failing");

    return 0;
}
