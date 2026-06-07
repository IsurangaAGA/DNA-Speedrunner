#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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

    if (index != -1) {
        table[index].count++;
    } else {
        if (tableSize >= MAX_KMERS) return;

        strcpy(table[tableSize].kmer, kmer);
        table[tableSize].count = 1;
        tableSize++;
    }
}

int main() {

    // FIXED PATH (change if needed)
    FILE *file = fopen("../data/genome.fna", "r");

    if (!file) {
        printf("File not found!\n");
        return 1;
    }

    printf("File opened successfully!\n");

    int k = 3;
    char line[10000];
    char *dna = malloc(MAX_DNA);
    if (!dna) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    int dnaLen = 0;

    // read file safely
    while (fgets(line, sizeof(line), file)) {

        if (line[0] == '>') continue;

        for (int i = 0; line[i]; i++) {
            char c = toupper(line[i]);

            if (c == 'A' || c == 'C' || c == 'G' || c == 'T') {
                if (dnaLen < MAX_DNA - 1) {
                    dna[dnaLen++] = c;
                }
            }
        }
    }

    fclose(file);

    printf("DNA length = %d\n", dnaLen);

    dna[dnaLen] = '\0';

    // k-mer extraction
    for (int i = 0; i <= dnaLen - k; i++) {

        char kmer[50];
        strncpy(kmer, dna + i, k);
        kmer[k] = '\0';

        addKmer(kmer);
    }

    // print results
    printf("\nK-mer frequencies:\n");

    for (int i = 0; i < tableSize; i++) {
        printf("%s -> %d\n", table[i].kmer, table[i].count);
    }

    free(dna);
    return 0;
}