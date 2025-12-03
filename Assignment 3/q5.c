#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

struct Editor {
    char **lines;
    int count;
    int capacity;
};

void fail(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void freeAll(struct Editor *e) {
    if (e->lines) {
    	int i;
        for (i = 0; i < e->count; i++) {
            free(e->lines[i]);
        }
        free(e->lines);
    }
    e->lines = NULL;
    e->count = 0;
    e->capacity = 0;
}

void growBuffer(struct Editor *e) {
    int newCapacity = e->capacity == 0 ? 2 : e->capacity * 2;
    char **newLines = (char **)realloc(e->lines, newCapacity * sizeof(char *));
    if (newLines == NULL) fail("realloc failed during growth");
    e->lines = newLines;
    e->capacity = newCapacity;
}

void shrinkToFit(struct Editor *e) {
    if (e->count < e->capacity) {
        char **newLines = (char **)realloc(e->lines, e->count * sizeof(char *));
        if (newLines == NULL && e->count > 0) fail("realloc failed during shrink");
        if (e->count > 0) {
            e->lines = newLines;
            e->capacity = e->count;
        } else {
            free(e->lines);
            e->lines = NULL;
            e->capacity = 0;
        }
    }
}

void insertLine(struct Editor *e, int index, const char *text) {
    if (index < 0 || index > e->count) {
        printf("Error: Invalid index for insertion.\n");
        return;
    }
    if (e->count == e->capacity) growBuffer(e);

    char *newLine = (char *)malloc(strlen(text) + 1);
    if (newLine == NULL) fail("malloc failed for new line");
    strcpy(newLine, text);

    if (index < e->count) {
        memmove(&e->lines[index + 1], &e->lines[index], (e->count - index) * sizeof(char *));
    }

    e->lines[index] = newLine;
    e->count++;
}

void deleteLine(struct Editor *e, int index) {
    if (index < 0 || index >= e->count) {
        printf("Error: Invalid index for deletion.\n");
        return;
    }

    free(e->lines[index]);

    if (index < e->count - 1) {
        memmove(&e->lines[index], &e->lines[index + 1], (e->count - 1 - index) * sizeof(char *));
    }
    e->count--;
    shrinkToFit(e);
}

void printAllLines(const struct Editor *e) {
	int i;
    for (i = 0; i < e->count; i++) {
        printf("%d: %s\n", i + 1, e->lines[i]);
    }
    printf("--- Total Lines: %d (Capacity: %d) ---\n", e->count, e->capacity);
}

void saveToFile(const struct Editor *e, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        perror("Error opening file for saving");
        return;
    }
    int i;
    for (i = 0; i < e->count; i++) {
        fprintf(f, "%s\n", e->lines[i]);
    }
    fclose(f);
    printf("Saved buffer to %s\n", filename);
}

void loadFromFile(struct Editor *e, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        perror("Error opening file for loading");
        return;
    }

    freeAll(e);
    e->capacity = 2;
    e->lines = (char **)malloc(e->capacity * sizeof(char *));
    if (e->lines == NULL) fail("malloc failed for initial load buffer");

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0;
        if (e->count == e->capacity) growBuffer(e);

        char *newLine = (char *)malloc(strlen(buffer) + 1);
        if (newLine == NULL) fail("malloc failed for loaded line");
        strcpy(newLine, buffer);
        e->lines[e->count++] = newLine;
    }

    fclose(f);
    shrinkToFit(e);
    printf("Loaded %d lines from %s\n", e->count, filename);
}

int main() {
    struct Editor e = { .lines = NULL, .count = 0, .capacity = 0 };
    char input[1024];
    char *token;
    int running = 1;

    while (running) {
        printf("Editor> ");
        if (fgets(input, sizeof(input), stdin) == NULL) break;
        input[strcspn(input, "\n")] = 0;

        token = strtok(input, " ");
        if (token == NULL) continue;

        if (strcmp(token, "insert") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) { printf("Usage: insert <index> <text>\n"); continue; }
            int index = atoi(token) - 1;
            char *text = strtok(NULL, "");
            if (text == NULL) { printf("Usage: insert <index> <text>\n"); continue; }
            insertLine(&e, index, text);

        } else if (strcmp(token, "append") == 0) {
            char *text = strtok(NULL, "");
            if (text == NULL) { printf("Usage: append <text>\n"); continue; }
            insertLine(&e, e.count, text);

        } else if (strcmp(token, "delete") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) { printf("Usage: delete <index>\n"); continue; }
            int index = atoi(token) - 1;
            deleteLine(&e, index);

        } else if (strcmp(token, "print") == 0) {
            printAllLines(&e);

        } else if (strcmp(token, "save") == 0) {
            char *filename = strtok(NULL, "");
            if (filename == NULL) filename = "editor_buffer.txt";
            saveToFile(&e, filename);

        } else if (strcmp(token, "load") == 0) {
            char *filename = strtok(NULL, "");
            if (filename == NULL) filename = "editor_buffer.txt";
            loadFromFile(&e, filename);

        } else if (strcmp(token, "quit") == 0 || strcmp(token, "exit") == 0) {
            running = 0;

        } else {
            printf("Unknown command. Commands: insert, append, delete, print, save, load, quit\n");
        }
    }

    freeAll(&e);
    return 0;
}
