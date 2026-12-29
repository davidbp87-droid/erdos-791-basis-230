/* Independent verification (implementation 2, C, bitset convolution by hand). */
#include <stdio.h>
#include <string.h>
static int A[26]={0,1,3,4,5,8,14,20,26,32,38,44,50,56,62,65,66,67,69,70,141,143,150,151,158,160};
static int covers(int*B,int n,int N){static unsigned char s[4096];memset(s,0,sizeof(s));
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)s[B[i]+B[j]]=1;
  for(int x=0;x<=N;x++)if(!s[x])return 0;return 1;}
int main(void){
  if(!covers(A,26,230)){printf("FAIL cover 230\n");return 1;}
  if(covers(A,26,231)){printf("FAIL 231 covered\n");return 1;}
  int B[26];memcpy(B,A,sizeof(A));B[25]=161;
  if(covers(B,26,230)){printf("FAIL negative control\n");return 1;}
  printf("VERIFY2 PASS: 26-element basis covers [0,230], not 231; negative control rejected\n");
  return 0;
}
