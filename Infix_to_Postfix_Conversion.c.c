/* Title: Infix to Postfix Expression Conversion Using Stack */
#include <stdio.h>
#define MAX 100

int F(char s)
{
    switch(s)
    {
        case '+':
        case '-': return 2;

        case '*':
        case '/': return 4;

        case '^': return 5;
        case '(': return 0;
        case '#': return -1;

        default: return 8;
    }
}

int G(char s)
{
    switch(s)
    {
        case '+':
        case '-': return 1;

        case '*':
        case '/': return 3;

        case '^': return 6;
        case '(': return 9;
        case ')': return 0;

        default: return 7;
    }
}

void infixToPostfix(char infix[], char postfix[])
{
    char stack[MAX];
    int top = -1, i, j = 0;
    char s;

    stack[++top] = '#';

    for(i = 0; infix[i] != '\0'; i++)
    {
        s = infix[i];

        if(s == ' ' || s == '\n')
            continue;

        while(F(stack[top]) > G(s))
            postfix[j++] = stack[top--];

        if(F(stack[top]) != G(s))
            stack[++top] = s;
        else
            top--;
    }

    while(stack[top] != '#')
        postfix[j++] = stack[top--];

    postfix[j] = '\0';
}

int main()
{
    char infix[MAX], postfix[MAX];

    printf("Enter infix expression:\n");
    fgets(infix, MAX, stdin);

    infixToPostfix(infix, postfix);

    printf("Postfix expression:\n");
    printf("%s\n", postfix);

    return 0;
}
