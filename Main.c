
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 100

typedef struct Node {
    char data;
    struct Node *left, *right;
} Node;

char ops[MAX], postfix[MAX];
Node *nodes[MAX];
int ot = -1, nt = -1;

int prec(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

int isop(char c) {
    return c == '+' || c == '-' || c == '*' ||
           c == '/' || c == '^';
}

Node *newNode(char c) {
    Node *n = malloc(sizeof(Node));
    if (!n) exit(1);
    n->data = c;
    n->left = n->right = NULL;
    return n;
}

int toPostfix(char in[], char out[]) {
    int i, k = 0;
    ot = -1;

    for (i = 0; in[i]; i++) {
        char c = in[i];
        if (isspace((unsigned char)c)) continue;

        if (isdigit((unsigned char)c)) {
            out[k++] = c;
        } else if (c == '(') {
            ops[++ot] = c;
        } else if (c == ')') {
            while (ot >= 0 && ops[ot] != '(')
                out[k++] = ops[ot--];
            if (ot < 0) return 0;
            ot--;
        } else if (isop(c)) {
            while (ot >= 0 && ops[ot] != '(' &&
                   (prec(ops[ot]) > prec(c) ||
                   (prec(ops[ot]) == prec(c) && c != '^')))
                out[k++] = ops[ot--];
            ops[++ot] = c;
        } else return 0;
    }

    while (ot >= 0) {
        if (ops[ot] == '(') return 0;
        out[k++] = ops[ot--];
    }
    out[k] = '\0';
    return k > 0;
}

Node *buildTree(char post[]) {
    nt = -1;
    for (int i = 0; post[i]; i++) {
        Node *n = newNode(post[i]);
        if (isop(post[i])) {
            if (nt < 1) return NULL;
            n->right = nodes[nt--];
            n->left = nodes[nt--];
        }
        nodes[++nt] = n;
    }
    return nt == 0 ? nodes[nt] : NULL;
}

void inorder(Node *r) {
    if (!r) return;
    if (isop(r->data)) printf("(");
    inorder(r->left);
    printf("%c", r->data);
    inorder(r->right);
    if (isop(r->data)) printf(")");
}

void preorder(Node *r) {
    if (!r) return;
    printf("%c ", r->data);
    preorder(r->left);
    preorder(r->right);
}

void postorder(Node *r) {
    if (!r) return;
    postorder(r->left);
    postorder(r->right);
    printf("%c ", r->data);
}

int evaluate(Node *r, int *valid) {
    int a, b;
    if (!isop(r->data)) return r->data - '0';
    a = evaluate(r->left, valid);
    b = evaluate(r->right, valid);

    switch (r->data) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) { *valid = 0; return 0; }
            return a / b;
        case '^': {
            int ans = 1;
            while (b-- > 0) ans *= a;
            return ans;
        }
    }
    return 0;
}

void freeTree(Node *r) {
    if (!r) return;
    freeTree(r->left);
    freeTree(r->right);
    free(r);
}

int main(void) {
    char infix[MAX], postfixExpr[MAX];
    Node *root;
    int valid = 1;

    printf("Expression Tree Calculator\n");
    printf("Enter expression : ");
    if (!fgets(infix, MAX, stdin)) return 1;

    if (!toPostfix(infix, postfixExpr)) {
        printf("Invalid expression!\n");
        return 1;
    }

    root = buildTree(postfixExpr);
    if (!root) {
        printf("Invalid expression!\n");
        return 1;
    }

    printf("\nPostfix: %s\n", postfixExpr);
    printf("Inorder: "); inorder(root);
    printf("\nPreorder: "); preorder(root);
    printf("\nPostorder: "); postorder(root);

    int result = evaluate(root, &valid);
    if (valid) printf("\nResult: %d\n", result);
    else printf("\nError: Division by zero!\n");
    freeTree(root);
    return 0;
}
