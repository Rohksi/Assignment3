#include<stdio.h>
#include<stdlib.h>

struct Stack
{
    int size;
    int top;
    char *S;
};

void create(struct Stack *st, int size){
    st->size = size;
    st->top = -1;
    st->S = (char *)malloc(st->size * sizeof(char));
}

void push(struct Stack *st, char x){
    if (st->top == st->size-1){
        printf("Stack Overflow.\n");
    }
    else
    {
        st->top++;
        st->S[st->top] = x;
    }
}

int isEmpty(struct Stack st){
    return st.top==-1;
}

char pop(struct Stack *st){
    char x = '\0';
    if(st->top == -1){
        printf("Stack Underflow.\n");
        return x;
    }
    else{
        x = st->S[st->top];
        st->top--;
    }
    return x;
}

void display(struct Stack st){
    int i;
    for(i = st.top; i >= 0; i--){
        printf("%c", st.S[i]);
    }
    printf("\n");
}

int isOperand(char x){
    if(x=='+' || x=='-' || x=='*' || x=='/'){
        return 0;
    }
    else{
        return 1;
    }
}

int precedence(char x){

    if(x=='+' || x=='-'){
        return 1;
    }
    if(x=='*' || x=='/'){
        return 2;
    }
    return 0;
    }


int main(){
    struct Stack st;
    create(&st, 100);
    char infix[]="a+b*c+d-e/f";
    char postfix[100] = {0};
    int i=0, j=0;

    while(infix[i]!='\0'){
        if(isOperand(infix[i])){
            postfix[j++] = infix[i++];
        }
        else{
            
            while(!isEmpty(st) && precedence(st.S[st.top]) >= precedence(infix[i])){
                postfix[j++] = pop(&st);
            }
            push(&st, infix[i++]);
        }
    }

    while(!isEmpty(st)){
        postfix[j++] = pop(&st);
    }
    postfix[j] = '\0';

    printf("Infix: %s\n", infix);
    printf("Postfix: %s\n", postfix);

    return 0;
}