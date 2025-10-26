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

int main(){
    struct Stack st;
    char string[] = "DataStructure";

    int n = strlen(string);
    create(&st, n);

    for(int i = 0; i < n; i++){
        push(&st, string[i]);
    }

    printf("Stack contents: ");
    display(st);


    return 0;
}