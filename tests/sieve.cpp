#include "../Mathematics/Number_Theory/sieve_of_eratosthenes.cpp"
int main(){ auto p=sieve_of_eratosthenes(100000); int c=0; for(int i=2;i<100000;i++) if(p[i]) c++;
 assert(c==9592); assert(p[97] && !p[91] && !p[1] && !p[0]); printf("sieve ok (%d primes < 1e5)\n",c); }
