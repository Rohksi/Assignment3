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
    char infix[]="3+7*5+4-5/2";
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

    i=0;
    int x1,x2,r=0;
    for(i=0;postfix[i]!='\0';i++)    
    {
        if(isOperand(postfix[i]))
        {
            push(&st,postfix[i]-'0');
        }
        else
        {            
            x2=pop(&st);
            x1=pop(&st);
            switch(postfix[i]){
                case'+':r=x1+x2;
                break;
                case'-':r=x1-x2;
                break;
                case'*':r=x1*x2;
                break;case'/':r=x1/x2;
                break;            
            }
            push(&st,r);
        }
    }

    printf("%d",st.S[st.top]); //Returning integer value
    return 0;
}