// main.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "simulator.h"

int main()
{
    int num_blocks, trace_len, choice;
    int trace[MAX_TRACE];
    int counts[MAX_BLOCKS] = {0};

    printf("---------------------------------------------------\n");
    printf("SSD WEAR LEVELING SIMULATOR (C Terminal Edition)\n");
    printf("---------------------------------------------------\n");

    printf("Enter number of blocks: ");
    scanf("%d", &num_blocks);
    printf("Enter trace length: ");
    scanf("%d", &trace_len);

    generate_trace("trace.txt", num_blocks, trace_len);
    int len = read_trace("trace.txt", trace);
    if (len == 0)
    {
        printf("Error: Empty or invalid trace file.\n");
        return 1;
    }

    printf("\nChoose Algorithm:\n");
    printf("1. Naive\n2. Greedy\n3. Dynamic\n4. Static\n> ");
    scanf("%d", &choice);

    printf("\nSimulating...\n");

    switch (choice)
    {
    case 1:
        simulate_naive(trace, len, num_blocks, counts);
        printf("[Algorithm: Naive]\n");
        break;
    case 2:
        simulate_greedy(trace, len, num_blocks, counts);
        printf("[Algorithm: Greedy]\n");
        break;
    case 3:
        simulate_dynamic(trace, len, num_blocks, counts);
        printf("[Algorithm: Dynamic]\n");
        break;
    case 4:
        simulate_static(trace, len, num_blocks, counts);
        printf("[Algorithm: Static]\n");
        break;
    default:
        printf("Invalid choice!\n");
        return 1;
    }

    // Display graph
    display_graph_terminal(counts, num_blocks, 1);
    compute_metrics(counts, num_blocks);

    
    FILE *out = fopen("output.txt", "w");
    for (int i = 0; i < num_blocks; i++)
    {
        fprintf(out, "%d\n", counts[i]);
    }
    fclose(out);
    printf("\nSimulation complete.\n");
    return 0;
}
