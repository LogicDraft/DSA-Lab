
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char x)
{
    stack[++top] = x;
}

char pop()
{
    return stack[top--];
}

int precedence(char op)
{
    switch(op)
    {
        case '^': return 3;
        case '*':
        case '/':
        case '%': return 2;
        case '+':
        case '-': return 1;
        default: return 0;
    }
}

int isOpening(char ch)
{
    return ch == '(' || ch == '{' || ch == '[';
}

int isClosing(char ch)
{
    return ch == ')' || ch == '}' || ch == ']';
}

int match(char open, char close)
{
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

int isOperator(char ch)
{
    return ch == '+' || ch == '-' ||
           ch == '*' || ch == '/' ||
           ch == '%' || ch == '^';
}

int validate(char infix[])
{
    int i, expectOperand = 1;
    char brackets[MAX];
    int btop = -1;

    for(i = 0; infix[i] != '\0'; i++)
    {
        char ch = infix[i];

        if(isspace(ch))
            continue;

        if(isalnum(ch))
        {
            if(!expectOperand)
                return 0;

            expectOperand = 0;
        }
        else if(isOpening(ch))
        {
            if(!expectOperand)
                return 0;

            brackets[++btop] = ch;
        }
        else if(isClosing(ch))
        {
            if(btop == -1 || !match(brackets[btop], ch))
                return 0;

            if(expectOperand)
                return 0;

            btop--;
            expectOperand = 0;
        }
        else if(isOperator(ch))
        {
            if(expectOperand)
                return 0;

            expectOperand = 1;
        }
        else
        {
            return 0;
        }
    }

    if(btop != -1 || expectOperand)
        return 0;

    return 1;
}

void infixToPostfix(char infix[], char postfix[])
{
    int i, j = 0;
    char ch;

    top = -1;

    for(i = 0; infix[i] != '\0'; i++)
    {
        ch = infix[i];

        if(isspace(ch))
            continue;

        if(isalnum(ch))
        {
            postfix[j++] = ch;
        }
        else if(isOpening(ch))
        {
            push(ch);
        }
        else if(isClosing(ch))
        {
            while(top != -1 && !isOpening(stack[top]))
                postfix[j++] = pop();

            pop();
        }
        else if(isOperator(ch))
        {
            while(top != -1 && !isOpening(stack[top]) &&
                 (precedence(stack[top]) > precedence(ch) ||
                 (precedence(stack[top]) == precedence(ch) &&
                  ch != '^')))
            {
                postfix[j++] = pop();
            }

            push(ch);
        }
    }

    while(top != -1)
        postfix[j++] = pop();

    postfix[j] = '\0';
}

int main()
{
    char infix[MAX], postfix[MAX];

    printf("Enter Infix Expression: ");
    fgets(infix, MAX, stdin);

    infix[strcspn(infix, "\n")] = '\0';

    if(validate(infix))
    {
        printf("\nValid Expression.");

        infixToPostfix(infix, postfix);

        printf("\nPostfix Expression: %s\n", postfix);
    }
    else
    {
        printf("\nInvalid Expression!");
    }

    return 0;
}
