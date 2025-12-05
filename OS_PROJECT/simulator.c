// simulator.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "simulator.h"

// Generate a random trace file
void generate_trace(const char *filename, int num_blocks, int num_writes)
{
     FILE *f = fopen(filename, "w");
     if (!f)
     {
          printf("Error: Unable to create %s\n", filename);
          return;
     }
     srand(time(NULL));
     for (int i = 0; i < num_writes; i++)
     {
          fprintf(f, "%d\n", rand() % num_blocks);
     }
     fclose(f);
     printf("[simulator] Generated trace: %s (%d writes, %d blocks)\n",
            filename, num_writes, num_blocks);
}

// Read trace from file
int read_trace(const char *filename, int *trace)
{
     FILE *f = fopen(filename, "r");
     if (!f)
     {
          printf("Error: Unable to open %s\n", filename);
          return 0;
     }
     int n = 0;
     while (fscanf(f, "%d", &trace[n]) == 1 && n < MAX_TRACE)
     {
          n++;
     }
     fclose(f);
     return n;
}

// ---------- Algorithms ----------

void simulate_naive(int *trace, int trace_len, int num_blocks, int *counts)
{
     for (int i = 0; i < trace_len; i++)
     {
          int block = trace[i] % num_blocks;
          counts[block]++;
     }
}

void simulate_greedy(int *trace, int trace_len, int num_blocks, int *counts)
{
     for (int i = 0; i < trace_len; i++)
     {
          int min_idx = 0;
          for (int j = 1; j < num_blocks; j++)
          {
               if (counts[j] < counts[min_idx])
                    min_idx = j;
          }
          counts[min_idx]++;
     }
}

void simulate_dynamic(int *trace, int trace_len, int num_blocks, int *counts)
{
     int *mapping = (int *)malloc(sizeof(int) * num_blocks);
     for (int i = 0; i < num_blocks; i++)
          mapping[i] = -1;

     for (int i = 0; i < trace_len; i++)
     {
          int logical = trace[i] % num_blocks;
          int phys;

          if (mapping[logical] != -1)
          {
               phys = mapping[logical];
          }
          else
          {
               // Assign least used block
               int min_idx = 0;
               for (int j = 1; j < num_blocks; j++)
               {
                    if (counts[j] < counts[min_idx])
                         min_idx = j;
               }
               mapping[logical] = min_idx;
               phys = min_idx;
          }
          counts[phys]++;
     }
     free(mapping);
}

void simulate_static(int *trace, int trace_len, int num_blocks, int *counts)
{
     // Do naive writes first
     for (int i = 0; i < trace_len; i++)
     {
          int block = trace[i] % num_blocks;
          counts[block]++;
          if (i % 500 == 0 && i > 0)
          {
               // Periodic balancing
               int max_idx = 0, min_idx = 0;
               for (int j = 1; j < num_blocks; j++)
               {
                    if (counts[j] > counts[max_idx])
                         max_idx = j;
                    if (counts[j] < counts[min_idx])
                         min_idx = j;
               }
               int move = (counts[max_idx] - counts[min_idx]) / 2;
               counts[max_idx] -= move;
               counts[min_idx] += move;
          }
     }
}

// ---------- Metrics & Display ----------

void compute_metrics(int *counts, int num_blocks)
{
     int min = counts[0], max = counts[0], sum = 0;
     for (int i = 0; i < num_blocks; i++)
     {
          if (counts[i] < min)
               min = counts[i];
          if (counts[i] > max)
               max = counts[i];
          sum += counts[i];
     }
     double avg = (double)sum / num_blocks;
     double variance = 0.0;
     for (int i = 0; i < num_blocks; i++)
     {
          variance += (counts[i] - avg) * (counts[i] - avg);
     }
     variance /= num_blocks;
     double stddev = sqrt(variance);

     printf("\n---------------------------------------------------\n");
     printf("Min writes: %d | Max writes: %d | Avg: %.2f | Std Dev: %.2f\n",
            min, max, avg, stddev);
     printf("Estimated Min Remaining Cycles: %d\n", PE_LIMIT - max);
     printf("---------------------------------------------------\n");
}

#ifdef _WIN32
#include <windows.h>
#endif

// ASCII bar graph visualization
void display_graph_terminal(int *counts, int num_blocks, int step)
{
     #ifdef _WIN32
     // Set console output to UTF-8
     SetConsoleOutputCP(65001);
     #endif

     printf("\nStep %d:\n", step);
     for (int i = 0; i < num_blocks; i++)
     {
          printf("Block %3d: ", i);
          for (int j = 0; j < counts[i]; j++)
               printf("█");
          printf(" (%d)\n", counts[i]);
     }
}