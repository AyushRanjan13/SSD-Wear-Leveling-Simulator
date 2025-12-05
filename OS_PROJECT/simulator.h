// simulator.h
#ifndef SIMULATOR_H
#define SIMULATOR_H

#define MAX_BLOCKS 1000
#define MAX_TRACE 10000
#define PE_LIMIT 3000

void generate_trace(const char *filename, int num_blocks, int num_writes);
int read_trace(const char *filename, int *trace);

void simulate_naive(int *trace, int trace_len, int num_blocks, int *counts);
void simulate_greedy(int *trace, int trace_len, int num_blocks, int *counts);
void simulate_dynamic(int *trace, int trace_len, int num_blocks, int *counts);
void simulate_static(int *trace, int trace_len, int num_blocks, int *counts);

void compute_metrics(int *counts, int num_blocks);
void display_graph_terminal(int *counts, int num_blocks, int step);

#endif