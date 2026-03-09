#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(){
  char line[100+1],*p=NULL;

  gets(line);
  p=(char*)malloc(strlen(line)+1);
  strcpy(p,line);
  puts(p);
  free(p);
  return 0;
}
