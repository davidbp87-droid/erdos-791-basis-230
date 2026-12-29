#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int N,M,A[128],inA[4096],r[4096];static double w[1024];
static unsigned long long rngs;
static unsigned rnd(){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return (unsigned)(rngs>>32);}
static double rndd(){return rnd()/4294967296.0;}
static void recount(){memset(r,0,sizeof(r));for(int i=0;i<M;i++)for(int j=0;j<M;j++){int s=A[i]+A[j];if(s<=N)r[s]++;}}
static int uncovered(){int u=0;for(int s=0;s<=N;s++)if(!r[s])u++;return u;}
static double cost(){double c=0;for(int s=0;s<=N;s++){if(!r[s])c+=w[s];else if(r[s]==1)c+=0.01;}return c;}
int main(int argc,char**argv){
 N=atoi(argv[1]); M=atoi(argv[5]); long iters=atol(argv[2]); rngs=strtoull(argv[3],0,10)|1;
 int A0[26]={0,1,3,4,6,10,13,15,21,29,37,45,53,61,69,77,85,93,99,101,104,108,110,111,113,114};
 int bestU=999,bestA[128];
 for(int restart=0;;restart++){
  memset(inA,0,sizeof(inA));for(int s=0;s<=N;s++)w[s]=1.0;
  double scale=(N*0.52)/114.0;
  for(int i=0;i<M;i++){double pos=(double)i/(M-1)*25;int lo=(int)pos;double fr=pos-lo;
    double v=A0[lo]*(1-fr)+(lo<25?A0[lo+1]:114)*fr; A[i]=(int)(v*scale+0.5);}
  if(restart>0)for(int i=2;i<M;i++)A[i]+=(int)(rnd()%25)-6;
  for(int i=0;i<M;i++){if(A[i]<0)A[i]=0;if(A[i]>N)A[i]=N;}A[0]=0;A[1]=1;
  for(int i=0;i<M;i++){while(inA[A[i]]){A[i]++;if(A[i]>N)A[i]=2;}inA[A[i]]=1;}
  recount(); double cur=cost();
  for(long it=0;it<iters;it++){
    if((it%20000)==19999){ // bump uncovered weights, decay
      for(int s=0;s<=N;s++){w[s]*=0.995;if(!r[s])w[s]+=1.0;if(w[s]<0.2)w[s]=0.2;}
      cur=cost();
    }
    int idx=2+rnd()%(M-2),old=A[idx],nw;
    if(rnd()%10<7){int unc[512],nu=0;for(int s=0;s<=N;s++)if(!r[s])unc[nu++]=s;
      if(nu){int s=unc[rnd()%nu];int j=rnd()%M;nw=s-A[j];if(nw<2||nw==old)nw=s/2;}
      else nw=old+(int)(rnd()%21)-10;
    } else if(rnd()%2)nw=old+(int)(rnd()%21)-10; else nw=rnd()%(N+1);
    if(nw<2||nw>N||inA[nw])continue;
    // apply
    for(int j=0;j<M;j++){int s=old+A[j];if(s<=N)r[s]--;if(j!=idx){s=A[j]+old;if(s<=N)r[s]--;}}
    A[idx]=nw;
    for(int j=0;j<M;j++){int s=nw+A[j];if(s<=N)r[s]++;if(j!=idx){s=A[j]+nw;if(s<=N)r[s]++;}}
    double nc=cost(); double T=0.15;
    if(nc<=cur||rndd()<exp(-(nc-cur)/T)){cur=nc;inA[old]=0;inA[nw]=1;
      int u=uncovered();
      if(u<bestU){bestU=u;memcpy(bestA,A,sizeof(A));
        printf("N=%d restart=%d it=%ld uncovered=%d A=",N,restart,it,u);
        int t[128];memcpy(t,A,sizeof(A));for(int i=0;i<M;i++)for(int j=i+1;j<M;j++)if(t[j]<t[i]){int x=t[i];t[i]=t[j];t[j]=x;}
        for(int i=0;i<M;i++)printf("%d%s",t[i],i<M-1?",":"\n");fflush(stdout);
        FILE*f=fopen(argv[4],"a");fprintf(f,"N=%d uncovered=%d A=",N,u);
        for(int i=0;i<M;i++)fprintf(f,"%d%s",t[i],i<M-1?",":"\n");fclose(f);
        if(u==0){printf("FOUND\n");return 0;}
      }
    } else {
      for(int j=0;j<M;j++){int s=nw+A[j];if(s<=N)r[s]--;if(j!=idx){s=A[j]+nw;if(s<=N)r[s]--;}}
      A[idx]=old;
      for(int j=0;j<M;j++){int s=old+A[j];if(s<=N)r[s]++;if(j!=idx){s=A[j]+old;if(s<=N)r[s]++;}}
    }
  }
 }
 return 0;
}
