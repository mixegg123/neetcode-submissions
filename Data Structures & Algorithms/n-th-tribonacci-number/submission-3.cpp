class Solution {
public:
    int tribonacci(int n) {
       //T3 = T2 + T1 + T0 
#if 0
        if(n<=2)
            return n == 0 ? 0 : 1;
        
        return tribonacci(n-1) + tribonacci(n-2) + tribonacci(n-3);
#else
       int t2 = 1, t1 = 1, t0 = 0;
        if(n<=2)
            return !n ?n: 1;
       
       int ans = 0;
       while(n>2)
       {
            ans = t2 + t1 + t0;
            //update: t3 = ans, t1 = t2, t0 = t1..
            t0 = t1;
            t1 = t2;
            t2 = ans;

            n--;
       }

       return ans;
#endif
    }
};