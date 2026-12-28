// Harjoitusprojekti 1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

typedef struct Node {
    char *line;
    struct Node *next;
} Node;

void free_list(Node *head) {
    while (head != NULL) {
        Node *next = head->next;
        free(head->line);
        free(head);
        head = next;
    }
}

void memory_error(Node *head, char *line) {
    free(line);
    free_list(head);
    fprintf(stderr, "malloc failed\n");
    exit(1);
}

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    FILE *output = stdout;
    Node *head = NULL;

    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        return 1;
    }

    if (argc >= 2) {
        input = fopen(argv[1], "r");

        if (input == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            return 1;
        }
    }

    if (argc == 3) {
        struct stat input_stat;
        struct stat output_stat;

        if (strcmp(argv[1], argv[2]) == 0) {
            fprintf(stderr, "Input and output file must differ\n");
            fclose(input);
            return 1;
        }

        if (stat(argv[1], &input_stat) == 0 &&
            stat(argv[2], &output_stat) == 0 &&
            input_stat.st_dev == output_stat.st_dev &&
            input_stat.st_ino == output_stat.st_ino) {

            fprintf(stderr, "Input and output file must differ\n");
            fclose(input);
            return 1;
        }

        output = fopen(argv[2], "w");

        if (output == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            fclose(input);
            return 1;
        }
    }

    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;

    while ((length = getline(&line, &capacity, input)) != -1) {

        Node *new_node = malloc(sizeof(Node));

        if (new_node == NULL) {
            memory_error(head, line);
        }
        new_node->line = malloc((size_t)length + 1);

        if (new_node->line == NULL) {
            free(new_node);
            memory_error(head, line);
        }
        memcpy(new_node->line, line, (size_t)length);
        new_node->line[length] = '\0';

        new_node->next = head;
        head = new_node;
    }

    free(line);

    if (ferror(input)) {
        fprintf(stderr, "error: cannot read input\n");
        free_list(head);
        if (input != stdin) fclose(input);
        if (output != stdout) fclose(output);
        return 1;
    }
    if (input != stdin) {
        fclose(input);
    }


    // Print the lines in reverse order
    Node *current = head;

    while (current != NULL) {
        size_t length = strlen(current->line);

        // Print the stored line
        if (fputs(current->line, output) == EOF) {
            fprintf(stderr, "error: cannot write output\n");
            free_list(head);
            if (output != stdout) fclose(output);
            return 1;
        }

        // Add a newline if the line does not end with one
        if (length > 0 && current->line[length - 1] != '\n') {
            if (fputc('\n', output) == EOF) {
                fprintf(stderr, "error: cannot write output\n");
                free_list(head);
                if (output != stdout) fclose(output);
                return 1;
            }
        }

        current = current->next;
    }


    free_list(head);

    if (output != stdout) {
        if (fclose(output) == EOF) {
            fprintf(stderr, "error: cannot write output\n");
            return 1;
        }
    } else if (fflush(stdout) == EOF) {
        fprintf(stderr, "error: cannot write output\n");
        return 1;
    }
    return 0;
}
