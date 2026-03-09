#include <stdio.h>
#include <stdlib.h>


typedef struct Node{
    int idx;
    struct Node *next;
    
}node;
int main(void){
int n,m,q;
scanf("%d %d %d",&n,&m,&q);

node *head,*p;
head=malloc(sizeof(node));
head->idx=1;
head->next=NULL;
p=head;
for (int i=2;i<=n;i++){
    p->next=malloc(sizeof(node));
    p=p->next;
    p->idx=i;
    p->next=NULL;
}
p->next=head;
p=head;
for (int i=1;i<q;i++)
 p=p->next;
node *pre=p;
while (pre->next !=p){
    pre=pre->next;
}
int remain=n;
while(remain>1){
  for (int i=1;i<m;i++)
 {   pre=p;
    p=p->next;
 }
 pre->next=p->next;
 free(p);
 p=pre->next;
 remain--;
}
printf("%d\n",p->idx);
return 0;










}


