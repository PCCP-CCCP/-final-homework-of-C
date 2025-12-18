#ifndef HASH_H
#define HASH_H

#include<string.h>

// two hash ,in order to escape the hash confict
//two long longs, imitate pair<,> in C++
typedef struct {
    long long first,second;
}PLL;

// the compare function of PLL
int compare_pll(const PLL* a, const PLL* b);

//compute hte hash number
PLL hash(const char s[]);

#endif