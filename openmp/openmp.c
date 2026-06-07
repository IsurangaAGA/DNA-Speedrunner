#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <omp.h>

#define MAX_KMERS 1000000
#define MAX_DNA 5000000

typedef struct {
    char kmer[50];
    int count;
} Kmer;

Kmer table[MAX_KMERS];
int tableSize = 0;

int findKmer(char *kmer) {
    for (int i = 0; i < tableSize; i++) {
        if (strcmp(table[i].kmer, kmer) == 0)
            return i;
    }
    return -1;
}

void addKmer(char *kmer) {

    int index = findKmer(kmer);

    #pragma omp critical
    {
        if (index != -1) {
            table[index].count++;
        } else {
            if (tableSize < MAX_KMERS) {
                strcpy(table[tableSize].kmer, kmer);
                table[tableSize].count = 1;
                tableSize++;
            }
        }
    }
}

int main() {

    FILE *file = fopen("../data/genome.fna", "r");

    if (!file) {
        printf("File not found!\n");
        return 1;
    }

    printf("File opened successfully!\n");

    int k = 3;
    char line[10000];

    char *dna = malloc(MAX_DNA);
    int dnaLen = 0;

    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '>') continue;

        for (int i = 0; line[i]; i++) {
            char c = toupper(line[i]);

            if (c == 'A' || c == 'C' || c == 'G' || c == 'T') {
                dna[dnaLen++] = c;
            }
        }
    }

    fclose(file);

    dna[dnaLen] = '\0';

    printf("DNA length = %d\n", dnaLen);

    double start = omp_get_wtime();

    #pragma omp parallel for
    for (int i = 0; i <= dnaLen - k; i++) {

        char kmer[50];
        strncpy(kmer, dna + i, k);
        kmer[k] = '\0';

        addKmer(kmer);
    }

    double end = omp_get_wtime();

    printf("\nK-mer frequencies:\n");

    for (int i = 0; i < tableSize; i++) {
        printf("%s -> %d\n", table[i].kmer, table[i].count);
    }

    printf("\nExecution Time: %f seconds\n", end - start);

    free(dna);
    return 0;
}