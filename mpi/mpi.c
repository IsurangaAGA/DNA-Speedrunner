#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <mpi.h>

#define MAX_DNA 10000000
#define K 3
#define TABLE_SIZE 100003

// --- Hash table structures ---
typedef struct Entry {
    char kmer[K + 1];
    int count;
    struct Entry *next;
} Entry;

typedef struct {
    Entry *buckets[TABLE_SIZE];
} HashTable;

// --- Hash function ---
unsigned int hash_fn(const char *kmer) {
    unsigned int h = 5381;
    for (int i = 0; i < K; i++)
        h = ((h << 5) + h) + kmer[i];
    return h % TABLE_SIZE;
}

// --- Insert or increment k-mer ---
void insert(HashTable *ht, const char *kmer) {
    unsigned int h = hash_fn(kmer);
    Entry *e = ht->buckets[h];
    while (e) {
        if (strncmp(e->kmer, kmer, K) == 0) { e->count++; return; }
        e = e->next;
    }
    Entry *newEntry = malloc(sizeof(Entry));
    strncpy(newEntry->kmer, kmer, K);
    newEntry->kmer[K] = '\0';
    newEntry->count = 1;
    newEntry->next = ht->buckets[h];
    ht->buckets[h] = newEntry;
}

// --- Free hash table ---
void free_table(HashTable *ht) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry *e = ht->buckets[i];
        while (e) { Entry *tmp = e; e = e->next; free(tmp); }
    }
}

// --- Flatten hash table to string for MPI transfer ---
// Format: "kmer count\n" per entry
char *serialize(HashTable *ht, int *outLen) {
    char *buf = malloc(MAX_DNA);
    int pos = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry *e = ht->buckets[i];
        while (e) {
            pos += snprintf(buf + pos, MAX_DNA - pos, "%s %d\n", e->kmer, e->count);
            e = e->next;
        }
    }
    *outLen = pos;
    return buf;
}

// --- Parse serialized string into hash table ---
void deserialize_into(HashTable *ht, const char *buf, int len) {
    char kmer[K + 1];
    int count;
    const char *ptr = buf;
    while (ptr < buf + len) {
        if (sscanf(ptr, "%s %d\n", kmer, &count) == 2) {
            unsigned int h = hash_fn(kmer);
            Entry *e = ht->buckets[h];
            while (e) {
                if (strncmp(e->kmer, kmer, K) == 0) { e->count += count; goto next; }
                e = e->next;
            }
            Entry *newEntry = malloc(sizeof(Entry));
            strncpy(newEntry->kmer, kmer, K);
            newEntry->kmer[K] = '\0';
            newEntry->count = count;
            newEntry->next = ht->buckets[h];
            ht->buckets[h] = newEntry;
        }
        next:
        ptr = strchr(ptr, '\n');
        if (!ptr) break;
        ptr++;
    }
}

int main(int argc, char *argv[]) {

    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    char *dna = malloc(MAX_DNA * sizeof(char));
    int dnaLen = 0;

    // --- Rank 0 reads the FASTA file ---
    if (rank == 0) {
        FILE *file = fopen("../data/genome.fna", "r");
        if (!file) {
            printf("File not found\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        char line[10000];
        while (fgets(line, sizeof(line), file)) {
            if (line[0] == '>') continue;
            for (int i = 0; line[i]; i++) {
                char c = toupper(line[i]);
                if (c=='A'||c=='C'||c=='G'||c=='T')
                    dna[dnaLen++] = c;
            }
        }
        fclose(file);
    }

    // --- Broadcast DNA to all processes ---
    MPI_Bcast(&dnaLen, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(dna, dnaLen, MPI_CHAR, 0, MPI_COMM_WORLD);

    // --- Start timing ---
    double t_start = MPI_Wtime();

    // --- Each process handles its chunk ---
    int chunk = dnaLen / size;
    int start = rank * chunk;
    int end = (rank == size - 1) ? dnaLen - K : start + chunk - 1;

    HashTable *localTable = calloc(1, sizeof(HashTable));

    char kmer[K + 1];
    kmer[K] = '\0';
    for (int i = start; i <= end; i++) {
        strncpy(kmer, dna + i, K);
        insert(localTable, kmer);
    }

    // --- Serialize local table ---
    int localLen = 0;
    char *localBuf = serialize(localTable, &localLen);

    // --- Gather all serialized tables to rank 0 ---
    int *recvLens = NULL;
    if (rank == 0) recvLens = malloc(size * sizeof(int));
    MPI_Gather(&localLen, 1, MPI_INT, recvLens, 1, MPI_INT, 0, MPI_COMM_WORLD);

    char *recvBuf = NULL;
    int *displs = NULL;
    int totalLen = 0;

    if (rank == 0) {
        displs = malloc(size * sizeof(int));
        displs[0] = 0;
        for (int i = 1; i < size; i++)
            displs[i] = displs[i-1] + recvLens[i-1];
        totalLen = displs[size-1] + recvLens[size-1];
        recvBuf = malloc(totalLen + 1);
        recvBuf[totalLen] = '\0';
    }

    MPI_Gatherv(localBuf, localLen, MPI_CHAR,
                recvBuf, recvLens, displs, MPI_CHAR,
                0, MPI_COMM_WORLD);

    // --- Rank 0 merges all results ---
    if (rank == 0) {
        HashTable *globalTable = calloc(1, sizeof(HashTable));
        for (int i = 0; i < size; i++) {
            deserialize_into(globalTable, recvBuf + displs[i], recvLens[i]);
        }

        double t_end = MPI_Wtime();
        printf("Time: %.4f seconds (processes: %d)\n", t_end - t_start, size);

        // --- Print top k-mers ---
        printf("\nTop k-mers (k=%d):\n", K);
        printf("%-10s %s\n", "K-mer", "Count");
        printf("--------------------\n");

        // Find top 10
        char topKmers[10][K+1];
        int topCounts[10];
        memset(topCounts, 0, sizeof(topCounts));

        for (int i = 0; i < TABLE_SIZE; i++) {
            Entry *e = globalTable->buckets[i];
            while (e) {
                for (int j = 0; j < 10; j++) {
                    if (e->count > topCounts[j]) {
                        for (int l = 9; l > j; l--) {
                            topCounts[l] = topCounts[l-1];
                            strncpy(topKmers[l], topKmers[l-1], K+1);
                        }
                        topCounts[j] = e->count;
                        strncpy(topKmers[j], e->kmer, K+1);
                        break;
                    }
                }
                e = e->next;
            }
        }

        for (int i = 0; i < 10 && topCounts[i] > 0; i++)
            printf("%-10s %d\n", topKmers[i], topCounts[i]);

        free_table(globalTable);
        free(globalTable);
        free(recvBuf);
        free(recvLens);
        free(displs);
    }

    free_table(localTable);
    free(localTable);
    free(localBuf);
    free(dna);
    MPI_Finalize();
    return 0;
}