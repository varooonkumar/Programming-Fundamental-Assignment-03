#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 4
#define MAX_LINE_LENGTH 1024

typedef struct {
    char **lines;
    int count;
    int capacity;
} EditorBuffer;
void initBuffer(EditorBuffer *buf) {
    (*buf).count = 0;
    (*buf).capacity = INITIAL_CAPACITY;
    (*buf).lines = (char **) malloc((*buf).capacity * sizeof(char *));
    if (!(*buf).lines) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
}
void insertLine(EditorBuffer *buf, int index, const char *text) {
    if (index < 0 || index > (*buf).count) index = (*buf).count;
    if ((*buf).count >= (*buf).capacity) {
        int newCap = (*buf).capacity * 2;
        char **tmp = (char **) realloc((*buf).lines, newCap * sizeof(char *));
        if (!tmp) {
            fprintf(stderr, "Memory reallocation failed!\n");
            exit(EXIT_FAILURE);
        }
        (*buf).lines = tmp;
        (*buf).capacity = newCap;
    }
    memmove(&(*buf).lines[index + 1], &(*buf).lines[index], ((*buf).count - index) * sizeof(char *));
    (*buf).lines[index] = (char *) malloc(strlen(text) + 1);
    if (!(*buf).lines[index]) {
        fprintf(stderr, "Memory allocation failed for line!\n");
        exit(EXIT_FAILURE);
    }
    strcpy((*buf).lines[index], text);
    (*buf).count++;
}
void deleteLine(EditorBuffer *buf, int index) {
    if (index < 0 || index >= (*buf).count) {
        printf("Invalid index.\n");
        return;
    }
    free((*buf).lines[index]);
    memmove(&(*buf).lines[index], &(*buf).lines[index + 1], ((*buf).count - index - 1) * sizeof(char *));
    (*buf).count--;
}
void printAllLines(const EditorBuffer *buf) {
    if ((*buf).count == 0) {
        printf("[Buffer is empty]\n");
        return;
    }
    for (int i = 0; i < (*buf).count; i++) {
        printf("%d: %s\n", i, (*buf).lines[i]);
    }
}
void freeAll(EditorBuffer *buf) {
    for (int i=0;i<(*buf).count;i++) {
        free((*buf).lines[i]);
    }
    free((*buf).lines);
    (*buf).lines = NULL;
    (*buf).count = 0;
    (*buf).capacity = 0;
}

void shrinkToFit(EditorBuffer *buf) {
    if ((*buf).count == 0) {
        free((*buf).lines);
        (*buf).lines = NULL;
        (*buf).capacity = 0;
        return;
    }
    char **tmp = (char **) realloc((*buf).lines, (*buf).count * sizeof(char *));
    if (!tmp) {
        fprintf(stderr, "Memory shrink failed!\n");
        exit(EXIT_FAILURE);
    }
    (*buf).lines = tmp;
    (*buf).capacity = (*buf).count;
}

void saveToFile(const EditorBuffer *buf, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        fprintf(stderr, "Failed to open file for writing.\n");
        exit(EXIT_FAILURE);
    }
    for (int i=0;i < (*buf).count;i++) {
        fprintf(fp, "%s\n", (*buf).lines[i]);
    }
    fclose(fp);
}

void loadFromFile(EditorBuffer *buf,const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Failed to open file for reading.\n");
        exit(EXIT_FAILURE);
    }
    freeAll(buf);
    initBuffer(buf);

    char temp[MAX_LINE_LENGTH];
    while (fgets(temp, MAX_LINE_LENGTH, fp)) {
        temp[strcspn(temp, "\n")] = 0;
        insertLine(buf, (*buf).count, temp);
    }
    fclose(fp);
}

int main() {
    EditorBuffer buf;
    initBuffer(&buf);

    int choice, index;
    char line[MAX_LINE_LENGTH], filename[256];

    while (1) {
        printf("\n--- Minimal Text Editor ---\n");
        printf("1. Insert Line\n2. Delete Line\n3. Print All Lines\n");
        printf("4. Shrink to Fit\n5. Save to File\n6. Load from File\n7. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) break;
        getchar();

        switch (choice) {
            case 1:
                printf("Insert at index: ");
                scanf("%d", &index);
                getchar();
                printf("Enter line: ");
                fgets(line, MAX_LINE_LENGTH, stdin);
                line[strcspn(line, "\n")] = 0;
                insertLine(&buf, index, line);
                break;
            case 2:
                printf("Delete index: ");
                scanf("%d", &index);
                getchar();
                deleteLine(&buf, index);
                break;
            case 3:
                printAllLines(&buf);
                break;
            case 4:
                shrinkToFit(&buf);
                printf("Shrunk buffer to fit %d lines.\n", buf.count);
                break;
            case 5:
                printf("Enter filename to save: ");
                fgets(filename, 256, stdin);
                filename[strcspn(filename, "\n")] = 0;
                saveToFile(&buf, filename);
                break;
            case 6:
                printf("Enter filename to load: ");
                fgets(filename, 256, stdin);
                filename[strcspn(filename, "\n")] = 0;
                loadFromFile(&buf, filename);
                break;
            case 7:
                freeAll(&buf);
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    freeAll(&buf);
    return 0;
}

