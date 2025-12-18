#include"hash.h"

static const int MOD=100000007;
static const int B1=211;
static const int B2=199;

int compare_pll(const PLL* a, const PLL* b){
    if(a->first!=b->first){
        return (a->first<b->first)?-1:1;
    }
    return (a->second<b->second)?-1:((a->second>b->second)?1:0);
}

PLL hash(const char s[]){
    int hash_num1=0,hash_num2=0;
    long long power1=1,power2=1;
    for(int i=strlen(s)-1;i>=0;i--){
        hash_num1=(hash_num1+(power1*s[i])%MOD)%MOD;
        hash_num2=(hash_num2+(power2*s[i])%MOD)%MOD;
        power1=(power1*B1)%MOD;
        power2=(power2*B2)%MOD;
    }
    PLL ans;
    ans.first=hash_num1;
    ans.second=hash_num2;
    return ans;
}