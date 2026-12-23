#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

typedef struct Node {
    char value[20];
    struct Node *left;
    struct Node *right;
} Node;

char input[MAX];
int pos = 0;

/* Create a new AST node */
Node* createNode(const char *value) {
    Node *node = (Node*)malloc(sizeof(Node));
    strcpy(node->value, value);
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* Skip spaces */
void skipSpaces() {
    while (input[pos] == ' ')
        pos++;
}

/* Parse identifier or number */
Node* parseOperand() {
    char token[20];
    int i = 0;

    skipSpaces();

    if (input[pos] == '(') {
        pos++;
        Node *node = NULL;

        node = NULL;
        /* Expression inside brackets */
        extern Node* parseExpression();
        node = parseExpression();

        skipSpaces();
        if (input[pos] == ')')
            pos++;

        return node;
    }

    while (isalnum((unsigned char)input[pos])) {
        token[i++] = input[pos++];
    }

    token[i] = '\0';

    if (i == 0) {
        printf("Invalid expression near position %d.\n", pos);
        exit(1);
    }

    return createNode(token);
}

/* Multiplication and division have higher priority */
Node* parseTerm() {
    Node *left = parseOperand();

    while (1) {
        skipSpaces();

        if (input[pos] == '*' || input[pos] == '/') {
            char op[2] = {input[pos], '\0'};
            pos++;

            Node *right = parseOperand();
            Node *parent = createNode(op);

            parent->left = left;
            parent->right = right;
            left = parent;
        } else {
            break;
        }
    }

    return left;
}

/* Addition and subtraction */
Node* parseExpression() {
    Node *left = parseTerm();

    while (1) {
        skipSpaces();

        if (input[pos] == '+' || input[pos] == '-') {
            char op[2] = {input[pos], '\0'};
            pos++;

            Node *right = parseTerm();
            Node *parent = createNode(op);

            parent->left = left;
            parent->right = right;
            left = parent;
        } else {
            break;
        }
    }

    return left;
}

/* Print AST sideways in terminal */
void printTree(Node *root, int level) {
    if (root == NULL)
        return;

    printTree(root->right, level + 1);

    for (int i = 0; i < level; i++)
        printf("    ");

    printf("%s\n", root->value);

    printTree(root->left, level + 1);
}

/* Create Graphviz DOT file */
void writeDot(Node *root, FILE *fp, int *id) {
    if (root == NULL)
        return;

    int current = (*id)++;
    fprintf(fp, "  node%d [label=\"%s\"];\n", current, root->value);

    if (root->left != NULL) {
        int leftStart = *id;
        writeDot(root->left, fp, id);
        fprintf(fp, "  node%d -> node%d [label=\"L\"];\n",
                current, leftStart);
    }

    if (root->right != NULL) {
        int rightStart = *id;
        writeDot(root->right, fp, id);
        fprintf(fp, "  node%d -> node%d [label=\"R\"];\n",
                current, rightStart);
    }
}

/* Free memory */
void freeTree(Node *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    printf("=====================================\n");
    printf("  ABSTRACT SYNTAX TREE GENERATOR\n");
    printf("=====================================\n\n");

    printf("Enter an expression: ");
    fgets(input, MAX, stdin);

    /* Remove newline */
    input[strcspn(input, "\n")] = '\0';

    pos = 0;

    Node *root = parseExpression();

    skipSpaces();

    if (input[pos] != '\0') {
        printf("\nError: Invalid expression near '%c'.\n", input[pos]);
        freeTree(root);
        return 1;
    }

    printf("\nAST in terminal:\n\n");
    printTree(root, 0);

    FILE *fp = fopen("ast.dot", "w");

    if (fp == NULL) {
        printf("\nCould not create ast.dot file.\n");
        freeTree(root);
        return 1;
    }

    fprintf(fp, "digraph AST {\n");
    fprintf(fp, "  rankdir=TB;\n");
    fprintf(fp, "  node [shape=circle];\n");

    int id = 0;
    writeDot(root, fp, &id);

    fprintf(fp, "}\n");
    fclose(fp);

    printf("\nAST DOT file created successfully: ast.dot\n");
    printf("Use Graphviz to convert ast.dot into a PNG image.\n");

    freeTree(root);

    return 0;
}