#include <stdio.h>
#define MAX 100

char stack[MAX],chr;
int top = -1;
void push(char chr){
if (top == MAX-1){
printf("\nStack Overflow!");
}
else{
stack[++top] = chr;
}
}
char pop(){
if (top == -1){
printf("\nStack Underflow");
}
else{
return stack[top--];
}
}

int oper(char op){
if (op == '*' || op == '/' || op == '+' || op == '-' || op == '^'){
return 1;
}
else{
return 0;
}
}
int prece(char sym){
if (sym == '^'){
return 3;
}
else if (sym == '*' || sym == '/'){
return 2;
}
else if (sym == '-' || sym == '+'){
return 1;
}
else{
return 0;
}
}
void infixtopostfix(char ex[]){
char postfix[MAX];
int tp = -1;
for (int i=0;ex[i]!='\0';i++){
char ch = ex[i];
if (ch == '(') {
push(ch);
}
else if (oper(ch)) { // if ch is an operator
if (oper(stack[top])) {
while (1) {
if (prece(stack[top]) >= prece(ch)) {
postfix[++tp] = pop();
}
else {
break;
}
}
push(ch);
}
else {
push(ch);
}
}
else if (ch == ')') {
while (stack[top] != '(') { // corrected syntax
postfix[++tp] = pop();
}

top(); // remove '(' from stack
}
else {
postfix[++tp] = ch; // operand
}
}
while (top != -1){
postfix[++tp] = pop();
}
for (int j=0;j<=tp;j++){
printf("%c",postfix[j]);
}
}

int main(){
char in[MAX];
printf("\nEnter an infix epression: ");
scanf("%s",in);
infixtopostfix(in);
return 0;
}
