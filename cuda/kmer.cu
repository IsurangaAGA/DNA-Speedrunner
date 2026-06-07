#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <cuda.h>

#define K 3
#define TABLE_SIZE 64  // 4^3

__global__ void countKmers(char *dna, int *counts, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i <= len - K) {
        int hash = 0;
        for (int j = 0; j < K; j++) {
            char c = dna[i + j];
            hash *= 4;
            if      (c == 'A') hash += 0;
            else if (c == 'C') hash += 1;
            else if (c == 'G') hash += 2;
            else if (c == 'T') hash += 3;
            else { hash = -1; break; }  // skip invalid
        }
        if (hash >= 0)
            atomicAdd(&counts[hash], 1);
    }
}

// Decode hash index back to k-mer string
void decodeKmer(int hash, int k, char *out) {
    char bases[] = "ACGT";
    for (int i = k - 1; i >= 0; i--) {
        out[i] = bases[hash % 4];
        hash /= 4;
    }
    out[k] = '\0';
}

int main() {
    FILE *file = fopen("../data/genome.fna", "r");
    if (!file) { printf("File not found\n"); return 1; }

    char *dna = (char*)malloc(10000000);
    int len = 0;
    char line[10000];

    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '>') continue;
        for (int i = 0; line[i]; i++) {
            char c = toupper(line[i]);  // fix: uppercase
            if (c=='A'||c=='C'||c=='G'||c=='T')
                dna[len++] = c;
        }
    }
    fclose(file);

    char *d_dna;
    int *d_counts;
    int counts[TABLE_SIZE] = {0};

    cudaMalloc(&d_dna, len);
    cudaMalloc(&d_counts, TABLE_SIZE * sizeof(int));
    cudaMemcpy(d_dna, dna, len, cudaMemcpyHostToDevice);
    cudaMemcpy(d_counts, counts, TABLE_SIZE * sizeof(int), cudaMemcpyHostToDevice);

    // Timing
    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);

    int threads = 1024;
    int blocks = (len + threads - 1) / threads;

    cudaEventRecord(start);
    countKmers<<<blocks, threads>>>(d_dna, d_counts, len);
    cudaEventRecord(stop);
    cudaEventSynchronize(stop);

    float ms;
    cudaEventElapsedTime(&ms, start, stop);

    cudaMemcpy(counts, d_counts, TABLE_SIZE * sizeof(int), cudaMemcpyDeviceToHost);

    printf("CUDA Execution Time: %.4f ms\n", ms);

    // Find and print top 10
    printf("\nTop k-mers (k=%d):\n", K);
    printf("%-10s %s\n", "K-mer", "Count");
    printf("--------------------\n");

    char kmer[K + 1];
    for (int t = 0; t < 10; t++) {
        int maxIdx = 0;
        for (int i = 1; i < TABLE_SIZE; i++)
            if (counts[i] > counts[maxIdx]) maxIdx = i;
        if (counts[maxIdx] == 0) break;
        decodeKmer(maxIdx, K, kmer);
        printf("%-10s %d\n", kmer, counts[maxIdx]);
        counts[maxIdx] = 0;
    }

    cudaFree(d_dna);
    cudaFree(d_counts);
    free(dna);
    return 0;
}