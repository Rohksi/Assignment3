#include<stdio.h>
#include<stdlib.h>
#include<string.h>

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

int isMatchingPair(char opening, char closing) {
    return (opening == '(' && closing == ')') ||
           (opening == '{' && closing == '}') ||
           (opening == '[' && closing == ']');
}

int main(){
    struct Stack st;
    char arr[]="(({}[]]))";
    int n = strlen(arr);
    create(&st, n);
    for(int i=0;i<n;i++){
        if(arr[i]=='(' || arr[i]=='{' || arr[i]=='['){
            push(&st,arr[i]);
        }
        else if(arr[i]==')' || arr[i]=='}' || arr[i]==']'){
            if(isEmpty(st)){
                printf("Paranthesis is unmatched");
                return 0;
            }
            if(!isMatchingPair(st.S[st.top], arr[i])){
                printf("Parenthesis is unmatched\n");
                return 0;
            }
            pop(&st);
        }
    }

    if(isEmpty(st)){
        printf("Parenthesis is matched\n");
    }
    else{
        printf("Parenthesis is unmatched\n");
    }
    
    return 0;
}